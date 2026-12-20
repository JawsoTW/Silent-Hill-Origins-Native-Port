// port 8501: RENDERER VULKAN, native: device, swapchain, frames, memory, streams, uploads, pipeline cache (ps2x_vk.h).
#include "ps2x_vk.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <vector>

namespace ps2x::vk
{
Fns f;
}

namespace
{
using namespace ps2x::vk;

constexpr VkDeviceSize kDeviceBlock = 64ull << 20; // GPU-only memory taken from the driver this much at a time
constexpr VkDeviceSize kHostBlock = 16ull << 20;   // host-visible (staging, streams)
constexpr VkDeviceSize kStreamChunk = 4ull << 20;

void say(const char *fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    std::fputs("[vk] port 8501: ", stderr);
    std::vfprintf(stderr, fmt, a);
    std::fputc('\n', stderr);
    va_end(a);
}

struct Block
{
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkDeviceSize size = 0;
    uint32_t type = 0;
    bool host = false, linear = false, dedicated = false;
    void *mapped = nullptr;
    struct Free
    {
        VkDeviceSize offset, size;
    };
    std::vector<Free> free; // sorted by offset
    int users = 0;
};

struct StreamChunk
{
    Buffer buf;
    VkDeviceSize used = 0;
};

struct Slot
{
    VkCommandPool pool = VK_NULL_HANDLE;
    VkCommandBuffer cmd = VK_NULL_HANDLE, up = VK_NULL_HANDLE; // up: uploads, submitted before cmd
    bool upOpen = false;
    VkFence fence = VK_NULL_HANDLE;
    VkSemaphore acquired = VK_NULL_HANDLE;
    bool submitted = false;
    bool acquireWaited = false; // (flushFrame waited for the window picture already)
    std::vector<StreamChunk> stream;
    size_t streamAt = 0;
    std::vector<Buffer> staging; // freed when this slot comes round again
    std::vector<std::function<void()>> later;
};

struct State
{
    bool on = false;
    SDL_Window *window = nullptr;
    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkPhysicalDevice phys = VK_NULL_HANDLE;
    VkPhysicalDeviceProperties props{};
    VkPhysicalDeviceMemoryProperties memProps{};
    VkDevice dev = VK_NULL_HANDLE;
    VkQueue queue = VK_NULL_HANDLE;
    uint32_t family = 0;
    VkPipelineCache cache = VK_NULL_HANDLE;
    std::string cacheFile;

    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkFormat format = VK_FORMAT_B8G8R8A8_UNORM;
    VkColorSpaceKHR colorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
    VkExtent2D extent{};
    std::vector<VkImage> images;
    std::vector<VkImageView> views;
    std::vector<VkSemaphore> rendered; // one per swapchain image
    bool vsync = true, remake = false;
    uint32_t imageIndex = 0;

    Slot slots[kFramesInFlight];
    int slot = 0;
    bool inFrame = false;
    uint64_t frame = 0;

    std::vector<Block> blocks;
    Stats stats;
} S;

bool ok(VkResult r, const char *what)
{
    if (r == VK_SUCCESS)
        return true;
    say("%s failed (VkResult %d)", what, static_cast<int>(r));
    return false;
}

// ---------------------------------------------------------------- memory
int findType(uint32_t bits, VkMemoryPropertyFlags want, VkMemoryPropertyFlags avoid = 0)
{
    for (uint32_t i = 0; i < S.memProps.memoryTypeCount; ++i)
        if ((bits & (1u << i)) && (S.memProps.memoryTypes[i].propertyFlags & want) == want &&
            !(S.memProps.memoryTypes[i].propertyFlags & avoid))
            return static_cast<int>(i);
    return -1;
}

int newBlock(uint32_t type, VkDeviceSize size, bool host, bool linear, bool dedicated)
{
    VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    ai.allocationSize = size;
    ai.memoryTypeIndex = type;
    Block b;
    if (f.vkAllocateMemory(S.dev, &ai, nullptr, &b.memory) != VK_SUCCESS)
        return -1;
    b.size = size;
    b.type = type;
    b.host = host;
    b.linear = linear;
    b.dedicated = dedicated;
    if (host && f.vkMapMemory(S.dev, b.memory, 0, VK_WHOLE_SIZE, 0, &b.mapped) != VK_SUCCESS)
    {
        f.vkFreeMemory(S.dev, b.memory, nullptr);
        return -1;
    }
    b.free.push_back({0, size});
    (host ? S.stats.hostBytes : S.stats.deviceBytes) += size;
    ++S.stats.blocks;
    for (size_t i = 0; i < S.blocks.size(); ++i)
        if (S.blocks[i].memory == VK_NULL_HANDLE)
        {
            S.blocks[i] = std::move(b);
            return static_cast<int>(i);
        }
    S.blocks.push_back(std::move(b));
    return static_cast<int>(S.blocks.size() - 1);
}

bool takeFrom(int bi, VkDeviceSize size, VkDeviceSize align, Alloc &out)
{
    Block &b = S.blocks[bi];
    for (size_t i = 0; i < b.free.size(); ++i)
    {
        const VkDeviceSize start = (b.free[i].offset + align - 1) / align * align;
        const VkDeviceSize end = b.free[i].offset + b.free[i].size;
        if (start + size > end)
            continue;
        const Block::Free was = b.free[i];
        b.free.erase(b.free.begin() + static_cast<long>(i));
        if (end > start + size)
            b.free.insert(b.free.begin() + static_cast<long>(i), {start + size, end - start - size});
        if (start > was.offset)
            b.free.insert(b.free.begin() + static_cast<long>(i), {was.offset, start - was.offset});
        out.memory = b.memory;
        out.offset = start;
        out.size = size;
        out.block = bi;
        out.mapped = b.mapped ? static_cast<char *>(b.mapped) + start : nullptr;
        ++b.users;
        return true;
    }
    return false;
}

bool allocKind(const VkMemoryRequirements &req, bool host, bool linear, Alloc &out)
{
    int type = host ? findType(req.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)
                    : findType(req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (type < 0 && !host)
        type = findType(req.memoryTypeBits, 0);
    if (type < 0)
        return false;
    const VkDeviceSize blockSize = host ? kHostBlock : kDeviceBlock;
    if (req.size > blockSize / 2) // big: its own allocation
    {
        const int bi = newBlock(static_cast<uint32_t>(type), req.size, host, linear, true);
        return bi >= 0 && takeFrom(bi, req.size, 1, out);
    }
    for (size_t i = 0; i < S.blocks.size(); ++i)
    {
        const Block &b = S.blocks[i];
        if (b.memory && !b.dedicated && b.type == static_cast<uint32_t>(type) && b.host == host && b.linear == linear &&
            takeFrom(static_cast<int>(i), req.size, req.alignment, out))
            return true;
    }
    const int bi = newBlock(static_cast<uint32_t>(type), blockSize, host, linear, false);
    return bi >= 0 && takeFrom(bi, req.size, req.alignment, out);
}

void giveBack(Alloc a)
{
    if (a.block < 0 || a.block >= static_cast<int>(S.blocks.size()))
        return;
    Block &b = S.blocks[a.block];
    auto it = std::lower_bound(b.free.begin(), b.free.end(), a.offset, [](const Block::Free &x, VkDeviceSize o) { return x.offset < o; });
    it = b.free.insert(it, {a.offset, a.size});
    if (it + 1 != b.free.end() && it->offset + it->size == (it + 1)->offset) // join with the next
    {
        it->size += (it + 1)->size;
        b.free.erase(it + 1);
    }
    if (it != b.free.begin() && (it - 1)->offset + (it - 1)->size == it->offset) // and the one before
    {
        (it - 1)->size += it->size;
        b.free.erase(it);
    }
    if (--b.users == 0 && b.dedicated) // a big one: straight back to the driver
    {
        (b.host ? S.stats.hostBytes : S.stats.deviceBytes) -= b.size;
        --S.stats.blocks;
        f.vkFreeMemory(S.dev, b.memory, nullptr);
        b = Block{};
    }
}

void deferred(std::function<void()> fn)
{
    if (!S.on)
        return;
    S.slots[S.slot].later.push_back(std::move(fn));
}

// ---------------------------------------------------------------- pipeline cache
struct CacheHeader // our file: this, then the driver's data
{
    char magic[8];
    uint32_t version, vendor, device, driver;
    uint8_t uuid[VK_UUID_SIZE];
    uint64_t size, hash;
};

std::filesystem::path pathOf(const std::string &utf8)
{
    return std::filesystem::path(std::u8string(utf8.begin(), utf8.end()));
}

uint64_t fnv(const uint8_t *p, size_t n)
{
    uint64_t h = 1469598103934665603ull;
    for (size_t i = 0; i < n; ++i)
        h = (h ^ p[i]) * 1099511628211ull;
    return h;
}

std::vector<uint8_t> loadCache()
{
    std::vector<uint8_t> data;
    if (S.cacheFile.empty())
        return data;
    std::ifstream in(pathOf(S.cacheFile), std::ios::binary);
    if (!in)
        return data;
    CacheHeader h{};
    if (!in.read(reinterpret_cast<char *>(&h), sizeof h) || std::memcmp(h.magic, "PS2XVKPC", 8) != 0 || h.version != 1)
        return data;
    if (h.vendor != S.props.vendorID || h.device != S.props.deviceID || h.driver != S.props.driverVersion ||
        std::memcmp(h.uuid, S.props.pipelineCacheUUID, VK_UUID_SIZE) != 0)
    {
        say("pipeline cache is from another GPU or driver: made again");
        return data;
    }
    if (h.size > (256ull << 20))
        return data;
    data.resize(static_cast<size_t>(h.size));
    if (!in.read(reinterpret_cast<char *>(data.data()), static_cast<std::streamsize>(data.size())) || fnv(data.data(), data.size()) != h.hash)
    {
        say("pipeline cache file damaged: made again");
        data.clear();
        return data;
    }
    // the driver's own header (Vulkan spec: length, version 1, vendor, device, uuid) must match too
    if (data.size() < 32 || data[4] != 1 || std::memcmp(&data[8], &S.props.vendorID, 4) != 0 || std::memcmp(&data[12], &S.props.deviceID, 4) != 0 ||
        std::memcmp(&data[16], S.props.pipelineCacheUUID, VK_UUID_SIZE) != 0)
        data.clear();
    return data;
}

void saveCache()
{
    if (S.cacheFile.empty() || !S.cache)
        return;
    size_t n = 0;
    if (f.vkGetPipelineCacheData(S.dev, S.cache, &n, nullptr) != VK_SUCCESS || n == 0)
        return;
    std::vector<uint8_t> data(n);
    if (f.vkGetPipelineCacheData(S.dev, S.cache, &n, data.data()) != VK_SUCCESS)
        return;
    data.resize(n);
    CacheHeader h{};
    std::memcpy(h.magic, "PS2XVKPC", 8);
    h.version = 1;
    h.vendor = S.props.vendorID;
    h.device = S.props.deviceID;
    h.driver = S.props.driverVersion;
    std::memcpy(h.uuid, S.props.pipelineCacheUUID, VK_UUID_SIZE);
    h.size = n;
    h.hash = fnv(data.data(), n);
    const std::filesystem::path p = pathOf(S.cacheFile), tmp = p.string() + ".new";
    std::error_code ec;
    std::filesystem::create_directories(p.parent_path(), ec);
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        out.write(reinterpret_cast<const char *>(&h), sizeof h);
        out.write(reinterpret_cast<const char *>(data.data()), static_cast<std::streamsize>(n));
        if (!out)
            return;
    }
    std::filesystem::rename(tmp, p, ec); // (whole file or the old one: never half a file)
    if (!ec)
        say("pipeline cache saved (%zu KB)", n / 1024);
}

// ---------------------------------------------------------------- swapchain
void dropSwapchain()
{
    for (VkImageView v : S.views)
        f.vkDestroyImageView(S.dev, v, nullptr);
    for (VkSemaphore s : S.rendered)
        f.vkDestroySemaphore(S.dev, s, nullptr);
    S.views.clear();
    S.rendered.clear();
    S.images.clear();
    if (S.swapchain)
        f.vkDestroySwapchainKHR(S.dev, S.swapchain, nullptr);
    S.swapchain = VK_NULL_HANDLE;
}

bool makeSwapchain()
{
    VkSurfaceCapabilitiesKHR caps{};
    f.vkGetPhysicalDeviceSurfaceCapabilitiesKHR(S.phys, S.surface, &caps);
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(S.window, &w, &h);
    VkExtent2D ext = caps.currentExtent;
    if (ext.width == 0xFFFFFFFFu)
        ext = {static_cast<uint32_t>(std::max(w, 1)), static_cast<uint32_t>(std::max(h, 1))};
    ext.width = std::clamp(ext.width, caps.minImageExtent.width, caps.maxImageExtent.width);
    ext.height = std::clamp(ext.height, caps.minImageExtent.height, caps.maxImageExtent.height);
    if (ext.width == 0 || ext.height == 0)
        return false; // minimised

    uint32_t n = 0;
    f.vkGetPhysicalDeviceSurfacePresentModesKHR(S.phys, S.surface, &n, nullptr);
    std::vector<VkPresentModeKHR> modes(n);
    f.vkGetPhysicalDeviceSurfacePresentModesKHR(S.phys, S.surface, &n, modes.data());
    VkPresentModeKHR mode = VK_PRESENT_MODE_FIFO_KHR; // vsync (always there)
    if (!S.vsync)
    {
        if (std::find(modes.begin(), modes.end(), VK_PRESENT_MODE_IMMEDIATE_KHR) != modes.end())
            mode = VK_PRESENT_MODE_IMMEDIATE_KHR;
        else if (std::find(modes.begin(), modes.end(), VK_PRESENT_MODE_MAILBOX_KHR) != modes.end())
            mode = VK_PRESENT_MODE_MAILBOX_KHR;
    }
    uint32_t count = std::max(caps.minImageCount + 1, 3u);
    if (caps.maxImageCount)
        count = std::min(count, caps.maxImageCount);

    VkSwapchainCreateInfoKHR ci{VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR};
    ci.surface = S.surface;
    ci.minImageCount = count;
    ci.imageFormat = S.format;
    ci.imageColorSpace = S.colorSpace;
    ci.imageExtent = ext;
    ci.imageArrayLayers = 1;
    ci.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    ci.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ci.preTransform = (caps.supportedTransforms & VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR) ? VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR : caps.currentTransform;
    ci.compositeAlpha = (caps.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR) ? VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR
                                                                                            : VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR;
    ci.presentMode = mode;
    ci.clipped = VK_TRUE;
    ci.oldSwapchain = S.swapchain;
    VkSwapchainKHR made = VK_NULL_HANDLE;
    const VkResult r = f.vkCreateSwapchainKHR(S.dev, &ci, nullptr, &made);
    dropSwapchain(); // (the old one too: it was handed to the new one as oldSwapchain)
    if (!ok(r, "the window's swapchain"))
        return false;
    S.swapchain = made;
    S.extent = ext;
    f.vkGetSwapchainImagesKHR(S.dev, S.swapchain, &n, nullptr);
    S.images.resize(n);
    f.vkGetSwapchainImagesKHR(S.dev, S.swapchain, &n, S.images.data());
    for (VkImage img : S.images)
    {
        VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        vi.image = img;
        vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
        vi.format = S.format;
        vi.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        VkImageView v = VK_NULL_HANDLE;
        f.vkCreateImageView(S.dev, &vi, nullptr, &v);
        S.views.push_back(v);
        VkSemaphoreCreateInfo si{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
        VkSemaphore s = VK_NULL_HANDLE;
        f.vkCreateSemaphore(S.dev, &si, nullptr, &s);
        S.rendered.push_back(s);
    }
    static int told = 0;
    if (told++ < 20)
        say("window %ux%u, %u pictures, %s", ext.width, ext.height, n,
            mode == VK_PRESENT_MODE_FIFO_KHR ? "vsync" : mode == VK_PRESENT_MODE_MAILBOX_KHR ? "no vsync (mailbox)" : "no vsync");
    S.remake = false;
    return true;
}

// ---------------------------------------------------------------- frame slot helpers
void waitSlot(Slot &s)
{
    if (s.submitted)
    {
        f.vkWaitForFences(S.dev, 1, &s.fence, VK_TRUE, UINT64_MAX);
        s.submitted = false;
    }
}

void recycleSlot(Slot &s) // (its last frame is done on the GPU)
{
    for (auto &fn : s.later)
        fn();
    s.later.clear();
    for (Buffer &b : s.staging)
    {
        f.vkDestroyBuffer(S.dev, b.buffer, nullptr);
        giveBack(b.mem);
    }
    s.staging.clear();
    for (StreamChunk &c : s.stream)
        c.used = 0;
    s.streamAt = 0;
}

void openUploads()
{
    Slot &s = S.slots[S.slot];
    if (s.upOpen)
        return;
    if (!S.inFrame) // the slot may still be in use by its last frame
    {
        waitSlot(s);
        recycleSlot(s);
        f.vkResetCommandPool(S.dev, s.pool, 0);
    }
    VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    f.vkBeginCommandBuffer(s.up, &bi);
    s.upOpen = true;
}

void barrier(VkCommandBuffer c, VkImage img, VkImageLayout from, VkImageLayout to, VkImageAspectFlags aspect, uint32_t levels, uint32_t layers = 1)
{
    VkImageMemoryBarrier2 b{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    b.srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    b.srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT;
    b.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    b.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
    b.oldLayout = from;
    b.newLayout = to;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = img;
    b.subresourceRange = {aspect, 0, levels, 0, layers}; // (port 8502: every layer of a texture array)
    VkDependencyInfo d{VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    d.imageMemoryBarrierCount = 1;
    d.pImageMemoryBarriers = &b;
    f.vkCmdPipelineBarrier2(c, &d);
}

VkImageAspectFlags aspectOf(VkFormat fmt)
{
    switch (fmt)
    {
    case VK_FORMAT_D16_UNORM:
    case VK_FORMAT_D32_SFLOAT:
        return VK_IMAGE_ASPECT_DEPTH_BIT;
    case VK_FORMAT_D24_UNORM_S8_UINT:
    case VK_FORMAT_D32_SFLOAT_S8_UINT:
        return VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
    default:
        return VK_IMAGE_ASPECT_COLOR_BIT;
    }
}

bool loadInstanceFns()
{
#define PS2X_VK_LOAD(n)                                                                                                \
    f.n = reinterpret_cast<PFN_##n>(f.vkGetInstanceProcAddr(S.instance, #n));                                          \
    if (!f.n)                                                                                                          \
    {                                                                                                                  \
        say("Vulkan has no %s", #n);                                                                                   \
        return false;                                                                                                  \
    }
    PS2X_VK_INSTANCE_FNS(PS2X_VK_LOAD)
#undef PS2X_VK_LOAD
    return true;
}

bool loadDeviceFns()
{
#define PS2X_VK_LOAD(n)                                                                                                \
    f.n = reinterpret_cast<PFN_##n>(f.vkGetDeviceProcAddr(S.dev, #n));                                                 \
    if (!f.n)                                                                                                          \
    {                                                                                                                  \
        say("the device has no %s", #n);                                                                               \
        return false;                                                                                                  \
    }
    PS2X_VK_DEVICE_FNS(PS2X_VK_LOAD)
#undef PS2X_VK_LOAD
    return true;
}

bool hasExt(VkPhysicalDevice p, const char *name)
{
    uint32_t n = 0;
    f.vkEnumerateDeviceExtensionProperties(p, nullptr, &n, nullptr);
    std::vector<VkExtensionProperties> e(n);
    f.vkEnumerateDeviceExtensionProperties(p, nullptr, &n, e.data());
    for (const auto &x : e)
        if (std::strcmp(x.extensionName, name) == 0)
            return true;
    return false;
}

// a queue family that draws and shows on our window (-1: none)
int drawFamily(VkPhysicalDevice p)
{
    uint32_t n = 0;
    f.vkGetPhysicalDeviceQueueFamilyProperties(p, &n, nullptr);
    std::vector<VkQueueFamilyProperties> q(n);
    f.vkGetPhysicalDeviceQueueFamilyProperties(p, &n, q.data());
    for (uint32_t i = 0; i < n; ++i)
    {
        VkBool32 present = VK_FALSE;
        f.vkGetPhysicalDeviceSurfaceSupportKHR(p, i, S.surface, &present);
        if ((q[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) && present)
            return static_cast<int>(i);
    }
    return -1;
}

bool usable(VkPhysicalDevice p, std::string &why)
{
    VkPhysicalDeviceProperties pr{};
    f.vkGetPhysicalDeviceProperties(p, &pr);
    if (pr.apiVersion < VK_API_VERSION_1_3)
    {
        why = "needs Vulkan 1.3";
        return false;
    }
    VkPhysicalDeviceVulkan13Features v13{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
    VkPhysicalDeviceFeatures2 f2{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    f2.pNext = &v13;
    f.vkGetPhysicalDeviceFeatures2(p, &f2);
    if (!v13.dynamicRendering || !v13.synchronization2)
    {
        why = "no dynamic rendering / synchronization2";
        return false;
    }
    if (!hasExt(p, VK_KHR_SWAPCHAIN_EXTENSION_NAME) || drawFamily(p) < 0)
    {
        why = "can't show pictures on this window";
        return false;
    }
    return true;
}

VkPhysicalDevice pickDevice(const Options &o)
{
    uint32_t n = 0;
    f.vkEnumeratePhysicalDevices(S.instance, &n, nullptr);
    std::vector<VkPhysicalDevice> all(n);
    f.vkEnumeratePhysicalDevices(S.instance, &n, all.data());
    VkPhysicalDevice byLuid = VK_NULL_HANDLE, byId = VK_NULL_HANDLE, best = VK_NULL_HANDLE;
    int seen = 0, bestRank = -1;
    for (VkPhysicalDevice p : all)
    {
        VkPhysicalDeviceIDProperties id{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES};
        VkPhysicalDeviceProperties2 p2{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
        p2.pNext = &id;
        f.vkGetPhysicalDeviceProperties2(p, &p2);
        const VkPhysicalDeviceProperties &pr = p2.properties;
        std::string why;
        const bool use = usable(p, why);
        say("found %s (%04x:%04x)%s%s", pr.deviceName, pr.vendorID, pr.deviceID, use ? "" : ": not usable, ", use ? "" : why.c_str());
        if (!use)
            continue;
        uint64_t luid = 0;
        std::memcpy(&luid, id.deviceLUID, sizeof luid);
        if (o.luid && id.deviceLUIDValid && luid == o.luid)
            byLuid = p;
        if (o.vendor && pr.vendorID == o.vendor && pr.deviceID == o.device && seen++ == o.index)
            byId = p;
        const int rank = pr.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? 3 : pr.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU ? 2
                         : pr.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU                                                       ? 0
                                                                                                                              : 1;
        if (rank > bestRank)
        {
            best = p;
            bestRank = rank;
        }
    }
    if (byLuid)
        return byLuid;
    if (byId)
        return byId;
    if (o.vendor)
        say("the chosen GPU (%04x:%04x) isn't usable with Vulkan: the fastest one used", o.vendor, o.device);
    return best;
}
} // namespace

namespace ps2x::vk
{
bool start(SDL_Window *window, const Options &o)
{
    if (S.on)
        return true;
    S = State{};
    S.window = window;
    S.vsync = o.vsync;
    S.cacheFile = o.pipelineCacheFile;
    if (!SDL_Vulkan_LoadLibrary(nullptr))
    {
        say("no Vulkan on this PC (%s)", SDL_GetError());
        return false;
    }
    f = Fns{};
    f.vkGetInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(SDL_Vulkan_GetVkGetInstanceProcAddr());
    f.vkCreateInstance = reinterpret_cast<PFN_vkCreateInstance>(f.vkGetInstanceProcAddr(nullptr, "vkCreateInstance"));
    f.vkEnumerateInstanceVersion =
        reinterpret_cast<PFN_vkEnumerateInstanceVersion>(f.vkGetInstanceProcAddr(nullptr, "vkEnumerateInstanceVersion"));
    uint32_t ver = VK_API_VERSION_1_0;
    if (f.vkEnumerateInstanceVersion)
        f.vkEnumerateInstanceVersion(&ver);
    if (!f.vkCreateInstance || ver < VK_API_VERSION_1_3)
    {
        say("this PC's Vulkan is older than 1.3");
        stop();
        return false;
    }
    Uint32 extCount = 0;
    const char *const *exts = SDL_Vulkan_GetInstanceExtensions(&extCount);
    std::vector<const char *> ext(exts, exts + extCount);
    std::vector<const char *> layers;
    if (o.validation)
        layers.push_back("VK_LAYER_KHRONOS_validation");
    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
    app.pApplicationName = "sho";
    app.pEngineName = "ps2x";
    app.apiVersion = VK_API_VERSION_1_3;
    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    ici.pApplicationInfo = &app;
    ici.enabledExtensionCount = static_cast<uint32_t>(ext.size());
    ici.ppEnabledExtensionNames = ext.data();
    ici.enabledLayerCount = static_cast<uint32_t>(layers.size());
    ici.ppEnabledLayerNames = layers.data();
    VkResult r = f.vkCreateInstance(&ici, nullptr, &S.instance);
    if (r == VK_ERROR_LAYER_NOT_PRESENT && !layers.empty())
    {
        say("validation layer not installed: started without it");
        ici.enabledLayerCount = 0;
        r = f.vkCreateInstance(&ici, nullptr, &S.instance);
    }
    if (!ok(r, "vkCreateInstance") || !loadInstanceFns())
    {
        stop();
        return false;
    }
    if (!SDL_Vulkan_CreateSurface(window, S.instance, nullptr, &S.surface))
    {
        say("no Vulkan surface on the window (%s)", SDL_GetError());
        stop();
        return false;
    }
    S.phys = pickDevice(o);
    if (!S.phys)
    {
        say("no GPU here can draw the game with Vulkan");
        stop();
        return false;
    }
    f.vkGetPhysicalDeviceProperties(S.phys, &S.props);
    f.vkGetPhysicalDeviceMemoryProperties(S.phys, &S.memProps);
    S.family = static_cast<uint32_t>(drawFamily(S.phys));

    const float prio = 1.0f;
    VkDeviceQueueCreateInfo qi{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
    qi.queueFamilyIndex = S.family;
    qi.queueCount = 1;
    qi.pQueuePriorities = &prio;
    VkPhysicalDeviceVulkan13Features v13{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
    v13.dynamicRendering = VK_TRUE;
    v13.synchronization2 = VK_TRUE;
    VkPhysicalDeviceFeatures2 feats{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    VkPhysicalDeviceFeatures2 have{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    f.vkGetPhysicalDeviceFeatures2(S.phys, &have);
    feats.features.samplerAnisotropy = have.features.samplerAnisotropy;
    feats.features.fillModeNonSolid = have.features.fillModeNonSolid;
    feats.features.independentBlend = have.features.independentBlend;
    feats.features.occlusionQueryPrecise = have.features.occlusionQueryPrecise; // port 10500: exact occlusion counts
    feats.pNext = &v13;
    const char *devExt[] = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
    VkDeviceCreateInfo dci{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    dci.pNext = &feats;
    dci.queueCreateInfoCount = 1;
    dci.pQueueCreateInfos = &qi;
    dci.enabledExtensionCount = 1;
    dci.ppEnabledExtensionNames = devExt;
    if (!ok(f.vkCreateDevice(S.phys, &dci, nullptr, &S.dev), "vkCreateDevice") || !loadDeviceFns())
    {
        stop();
        return false;
    }
    f.vkGetDeviceQueue(S.dev, S.family, 0, &S.queue);

    // the window's picture format: plain 8-bit BGRA / RGBA (not sRGB: the game's colours go out as OpenGL sends them)
    uint32_t n = 0;
    f.vkGetPhysicalDeviceSurfaceFormatsKHR(S.phys, S.surface, &n, nullptr);
    std::vector<VkSurfaceFormatKHR> fmts(n);
    f.vkGetPhysicalDeviceSurfaceFormatsKHR(S.phys, S.surface, &n, fmts.data());
    bool picked = false;
    for (VkFormat want : {VK_FORMAT_B8G8R8A8_UNORM, VK_FORMAT_R8G8B8A8_UNORM})
        for (const auto &sf : fmts)
            if (!picked && sf.format == want && sf.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
            {
                S.format = sf.format;
                S.colorSpace = sf.colorSpace;
                picked = true;
            }
    if (!picked && !fmts.empty())
    {
        S.format = fmts[0].format;
        S.colorSpace = fmts[0].colorSpace;
    }

    // pipeline cache (from disk when it is this GPU's and this driver's)
    const std::vector<uint8_t> cached = loadCache();
    VkPipelineCacheCreateInfo pci{VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
    pci.initialDataSize = cached.size();
    pci.pInitialData = cached.empty() ? nullptr : cached.data();
    if (f.vkCreatePipelineCache(S.dev, &pci, nullptr, &S.cache) != VK_SUCCESS)
    {
        pci.initialDataSize = 0;
        pci.pInitialData = nullptr;
        f.vkCreatePipelineCache(S.dev, &pci, nullptr, &S.cache);
    }
    if (!cached.empty())
        say("pipeline cache loaded (%zu KB)", cached.size() / 1024);

    for (Slot &s : S.slots)
    {
        VkCommandPoolCreateInfo cp{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
        cp.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
        cp.queueFamilyIndex = S.family;
        f.vkCreateCommandPool(S.dev, &cp, nullptr, &s.pool);
        VkCommandBufferAllocateInfo ca{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
        ca.commandPool = s.pool;
        ca.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        ca.commandBufferCount = 2;
        VkCommandBuffer two[2]{};
        f.vkAllocateCommandBuffers(S.dev, &ca, two);
        s.cmd = two[0];
        s.up = two[1];
        VkFenceCreateInfo fi{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
        f.vkCreateFence(S.dev, &fi, nullptr, &s.fence);
        VkSemaphoreCreateInfo si{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
        f.vkCreateSemaphore(S.dev, &si, nullptr, &s.acquired);
    }
    S.on = true;
    makeSwapchain(); // (minimised at start: made at the first beginFrame instead)
    say("VULKAN is drawing on: %s (driver %u.%u.%u, Vulkan %u.%u)", S.props.deviceName, VK_API_VERSION_MAJOR(S.props.driverVersion),
        VK_API_VERSION_MINOR(S.props.driverVersion), VK_API_VERSION_PATCH(S.props.driverVersion), VK_API_VERSION_MAJOR(S.props.apiVersion),
        VK_API_VERSION_MINOR(S.props.apiVersion));
    return true;
}

bool running() { return S.on; }

void stop()
{
    if (S.dev)
    {
        f.vkDeviceWaitIdle(S.dev);
        saveCache();
        for (Slot &s : S.slots)
        {
            recycleSlot(s);
            for (StreamChunk &c : s.stream)
            {
                f.vkDestroyBuffer(S.dev, c.buf.buffer, nullptr);
                giveBack(c.buf.mem);
            }
            if (s.fence)
                f.vkDestroyFence(S.dev, s.fence, nullptr);
            if (s.acquired)
                f.vkDestroySemaphore(S.dev, s.acquired, nullptr);
            if (s.pool)
                f.vkDestroyCommandPool(S.dev, s.pool, nullptr);
        }
        dropSwapchain();
        if (S.cache)
            f.vkDestroyPipelineCache(S.dev, S.cache, nullptr);
        for (Block &b : S.blocks)
            if (b.memory)
                f.vkFreeMemory(S.dev, b.memory, nullptr);
        f.vkDestroyDevice(S.dev, nullptr);
    }
    if (S.surface)
        f.vkDestroySurfaceKHR(S.instance, S.surface, nullptr);
    if (S.instance)
        f.vkDestroyInstance(S.instance, nullptr);
    S = State{};
}

VkDevice device() { return S.dev; }
VkPhysicalDevice physicalDevice() { return S.phys; }
VkQueue queue() { return S.queue; }
uint32_t queueFamily() { return S.family; }
VkPipelineCache pipelineCache() { return S.cache; }
const VkPhysicalDeviceProperties &properties() { return S.props; }
const char *gpuName() { return S.props.deviceName; }

bool beginFrame()
{
    if (!S.on || S.inFrame)
        return S.inFrame;
    if (S.remake || !S.swapchain)
    {
        f.vkDeviceWaitIdle(S.dev);
        if (!makeSwapchain())
            return false;
    }
    Slot &s = S.slots[S.slot];
    const uint64_t t0 = SDL_GetTicksNS(); // (port 10506)
    if (!s.upOpen)
    {
        waitSlot(s);
        recycleSlot(s);
        f.vkResetCommandPool(S.dev, s.pool, 0);
    }
    const uint64_t t1 = SDL_GetTicksNS();
    VkResult r = f.vkAcquireNextImageKHR(S.dev, S.swapchain, UINT64_MAX, s.acquired, VK_NULL_HANDLE, &S.imageIndex);
    S.stats.slotWaitNs += t1 - t0, S.stats.acquireNs += SDL_GetTicksNS() - t1, ++S.stats.frames; // (port 10506)
    if (r == VK_ERROR_OUT_OF_DATE_KHR)
    {
        S.remake = true;
        return false;
    }
    if (r == VK_SUBOPTIMAL_KHR)
        S.remake = true; // (this one is still shown; remade next frame)
    else if (!ok(r, "vkAcquireNextImageKHR"))
        return false;
    VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    f.vkBeginCommandBuffer(s.cmd, &bi);
    barrier(s.cmd, S.images[S.imageIndex], VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_ASPECT_COLOR_BIT, 1);
    S.inFrame = true;
    ++S.frame;
    return true;
}

VkCommandBuffer cmd() { return S.slots[S.slot].cmd; }
VkImage windowImage() { return S.images.empty() ? VK_NULL_HANDLE : S.images[S.imageIndex]; }
VkImageView windowView() { return S.views.empty() ? VK_NULL_HANDLE : S.views[S.imageIndex]; }
VkFormat windowFormat() { return S.format; }
VkExtent2D windowExtent() { return S.extent; }
uint64_t frameNumber() { return S.frame; }
int frameSlot() { return S.slot; }

void endFrame()
{
    if (!S.inFrame)
        return;
    Slot &s = S.slots[S.slot];
    barrier(s.cmd, S.images[S.imageIndex], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, VK_IMAGE_ASPECT_COLOR_BIT, 1);
    f.vkEndCommandBuffer(s.cmd);
    VkCommandBufferSubmitInfo cbs[2]{};
    uint32_t nc = 0;
    if (s.upOpen)
    {
        f.vkEndCommandBuffer(s.up);
        s.upOpen = false;
        cbs[nc] = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO};
        cbs[nc++].commandBuffer = s.up;
    }
    cbs[nc] = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO};
    cbs[nc++].commandBuffer = s.cmd;
    VkSemaphoreSubmitInfo wait{VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO};
    wait.semaphore = s.acquired;
    wait.stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_2_TRANSFER_BIT;
    VkSemaphoreSubmitInfo signal{VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO};
    signal.semaphore = S.rendered[S.imageIndex];
    signal.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    VkSubmitInfo2 si{VK_STRUCTURE_TYPE_SUBMIT_INFO_2};
    si.waitSemaphoreInfoCount = s.acquireWaited ? 0 : 1;
    si.pWaitSemaphoreInfos = &wait;
    s.acquireWaited = false;
    si.commandBufferInfoCount = nc;
    si.pCommandBufferInfos = cbs;
    si.signalSemaphoreInfoCount = 1;
    si.pSignalSemaphoreInfos = &signal;
    f.vkResetFences(S.dev, 1, &s.fence);
    const uint64_t t0 = SDL_GetTicksNS(); // (port 10506)
    ok(f.vkQueueSubmit2(S.queue, 1, &si, s.fence), "vkQueueSubmit2");
    const uint64_t t1 = SDL_GetTicksNS();
    S.stats.submitNs += t1 - t0;
    s.submitted = true;
    VkPresentInfoKHR pi{VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
    pi.waitSemaphoreCount = 1;
    pi.pWaitSemaphores = &S.rendered[S.imageIndex];
    pi.swapchainCount = 1;
    pi.pSwapchains = &S.swapchain;
    pi.pImageIndices = &S.imageIndex;
    const VkResult r = f.vkQueuePresentKHR(S.queue, &pi);
    S.stats.presentNs += SDL_GetTicksNS() - t1; // (port 10506)
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR)
        S.remake = true;
    S.inFrame = false;
    S.slot = (S.slot + 1) % kFramesInFlight;
}

void flushFrame()
{
    if (!S.inFrame)
        return;
    Slot &s = S.slots[S.slot];
    f.vkEndCommandBuffer(s.cmd);
    VkCommandBufferSubmitInfo cbs[2]{};
    uint32_t nc = 0;
    if (s.upOpen)
    {
        f.vkEndCommandBuffer(s.up);
        s.upOpen = false;
        cbs[nc] = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO};
        cbs[nc++].commandBuffer = s.up;
    }
    cbs[nc] = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO};
    cbs[nc++].commandBuffer = s.cmd;
    VkSemaphoreSubmitInfo wait{VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO};
    wait.semaphore = s.acquired;
    wait.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    VkSubmitInfo2 si{VK_STRUCTURE_TYPE_SUBMIT_INFO_2};
    si.waitSemaphoreInfoCount = s.acquireWaited ? 0 : 1;
    si.pWaitSemaphoreInfos = &wait;
    si.commandBufferInfoCount = nc;
    si.pCommandBufferInfos = cbs;
    f.vkResetFences(S.dev, 1, &s.fence);
    const uint64_t t0 = SDL_GetTicksNS(); // (port 10506: a read back mid-frame waits for the GPU to finish everything)
    ok(f.vkQueueSubmit2(S.queue, 1, &si, s.fence), "vkQueueSubmit2 (flush)");
    f.vkWaitForFences(S.dev, 1, &s.fence, VK_TRUE, UINT64_MAX);
    ++S.stats.flushes, S.stats.flushNs += SDL_GetTicksNS() - t0;
    s.acquireWaited = true;
    // (the staging and stream memory stay until the slot comes round again; only the command buffers start over)
    f.vkResetCommandPool(S.dev, s.pool, 0);
    VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    f.vkBeginCommandBuffer(s.cmd, &bi);
}
bool inFrame() { return S.inFrame; }

void setVsync(bool on)
{
    if (on != S.vsync)
    {
        S.vsync = on;
        S.remake = true;
    }
}
void windowResized() { S.remake = true; }

bool allocFor(const VkMemoryRequirements &req, bool hostVisible, Alloc &out) { return allocKind(req, hostVisible, false, out); }
void freeAlloc(Alloc &a)
{
    const Alloc copy = a;
    a = Alloc{};
    if (!S.inFrame && !S.slots[0].submitted && !S.slots[1].submitted)
        giveBack(copy);
    else
        deferred([copy] { giveBack(copy); });
}

bool makeImage(Image &out, VkFormat fmt, uint32_t w, uint32_t h, uint32_t levels, VkImageUsageFlags usage, uint32_t arrayLayers)
{
    out = Image{};
    VkImageCreateInfo ci{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    ci.imageType = VK_IMAGE_TYPE_2D;
    ci.format = fmt;
    ci.extent = {std::max(w, 1u), std::max(h, 1u), 1};
    ci.mipLevels = std::max(levels, 1u);
    ci.arrayLayers = std::max(arrayLayers, 1u); // port 8502: arrayLayers 0 = a plain 2D picture, else a 2D array
    ci.samples = VK_SAMPLE_COUNT_1_BIT;
    ci.tiling = VK_IMAGE_TILING_OPTIMAL;
    ci.usage = usage | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    ci.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ci.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    if (!ok(f.vkCreateImage(S.dev, &ci, nullptr, &out.image), "vkCreateImage"))
        return false;
    VkMemoryRequirements req{};
    f.vkGetImageMemoryRequirements(S.dev, out.image, &req);
    if (!allocKind(req, false, false, out.mem))
    {
        say("out of GPU memory for a %ux%u picture", w, h);
        f.vkDestroyImage(S.dev, out.image, nullptr);
        out.image = VK_NULL_HANDLE;
        return false;
    }
    f.vkBindImageMemory(S.dev, out.image, out.mem.memory, out.mem.offset);
    VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    vi.image = out.image;
    vi.viewType = arrayLayers ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D;
    vi.format = fmt;
    vi.subresourceRange = {aspectOf(fmt) & ~VK_IMAGE_ASPECT_STENCIL_BIT, 0, ci.mipLevels, 0, ci.arrayLayers};
    f.vkCreateImageView(S.dev, &vi, nullptr, &out.view);
    out.format = fmt;
    out.width = ci.extent.width;
    out.height = ci.extent.height;
    out.levels = ci.mipLevels;
    out.layers = ci.arrayLayers;
    out.arrayed = arrayLayers != 0;
    return true;
}

void freeImage(Image &img)
{
    if (!img.image)
        return;
    const VkImage i = img.image;
    const VkImageView v = img.view;
    const Alloc m = img.mem;
    img = Image{};
    deferred([i, v, m] {
        f.vkDestroyImageView(S.dev, v, nullptr);
        f.vkDestroyImage(S.dev, i, nullptr);
        giveBack(m);
    });
}

bool makeBuffer(Buffer &out, VkDeviceSize size, VkBufferUsageFlags usage, bool hostVisible)
{
    out = Buffer{};
    VkBufferCreateInfo ci{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    ci.size = std::max<VkDeviceSize>(size, 4);
    ci.usage = usage | (hostVisible ? 0 : VK_BUFFER_USAGE_TRANSFER_DST_BIT);
    ci.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    if (!ok(f.vkCreateBuffer(S.dev, &ci, nullptr, &out.buffer), "vkCreateBuffer"))
        return false;
    VkMemoryRequirements req{};
    f.vkGetBufferMemoryRequirements(S.dev, out.buffer, &req);
    if (!allocKind(req, hostVisible, true, out.mem))
    {
        f.vkDestroyBuffer(S.dev, out.buffer, nullptr);
        out.buffer = VK_NULL_HANDLE;
        return false;
    }
    f.vkBindBufferMemory(S.dev, out.buffer, out.mem.memory, out.mem.offset);
    out.size = ci.size;
    return true;
}

void freeBuffer(Buffer &b)
{
    if (!b.buffer)
        return;
    const VkBuffer x = b.buffer;
    const Alloc m = b.mem;
    b = Buffer{};
    deferred([x, m] {
        f.vkDestroyBuffer(S.dev, x, nullptr);
        giveBack(m);
    });
}

void later(void (*fn)(void *), void *arg)
{
    deferred([fn, arg] { fn(arg); });
}

Slice stream(VkDeviceSize size, VkDeviceSize align)
{
    Slot &s = S.slots[S.slot];
    for (;;)
    {
        if (s.streamAt < s.stream.size())
        {
            StreamChunk &c = s.stream[s.streamAt];
            const VkDeviceSize at = (c.used + align - 1) / align * align;
            if (at + size <= c.buf.size)
            {
                c.used = at + size;
                S.stats.streamPeak = std::max<uint64_t>(S.stats.streamPeak, (s.streamAt * kStreamChunk) + c.used);
                return {c.buf.buffer, at, static_cast<char *>(c.buf.mem.mapped) + at};
            }
            ++s.streamAt;
            continue;
        }
        StreamChunk c;
        if (!makeBuffer(c.buf, std::max(kStreamChunk, size + align),
                        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT |
                            VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                        true))
            return {};
        s.stream.push_back(c);
    }
}

void transition(VkCommandBuffer c, Image &img, VkImageLayout to)
{
    if (img.layout == to)
        return;
    barrier(c, img.image, img.layout, to, aspectOf(img.format), img.levels, img.layers);
    img.layout = to;
}

void uploadImage(Image &img, uint32_t level, int32_t x, int32_t y, uint32_t w, uint32_t h, const void *pixels, size_t bytes, uint32_t layer)
{
    if (!S.on || !img.image || !pixels || bytes == 0)
        return;
    openUploads();
    Slot &s = S.slots[S.slot];
    Buffer st;
    if (!makeBuffer(st, bytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true))
        return;
    std::memcpy(st.mem.mapped, pixels, bytes);
    s.staging.push_back(st);
    transition(s.up, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkBufferImageCopy r{};
    r.imageSubresource = {aspectOf(img.format) & ~VK_IMAGE_ASPECT_STENCIL_BIT, level, layer, 1};
    r.imageOffset = {x, y, 0};
    r.imageExtent = {w, h, 1};
    f.vkCmdCopyBufferToImage(s.up, st.buffer, img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
    transition(s.up, img, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
}

static void bufferBarrier(VkCommandBuffer c, VkBuffer buf, bool beforeCopy)
{
    VkBufferMemoryBarrier2 m{VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2};
    if (beforeCopy) // (earlier draws reading it, earlier copies writing it: done first)
    {
        m.srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
        m.srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT;
        m.dstStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT;
        m.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    }
    else
    {
        m.srcStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT;
        m.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
        // (port 8502: uniform buffers too, read by either stage)
        m.dstStageMask = VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
        m.dstAccessMask = VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT | VK_ACCESS_2_INDEX_READ_BIT | VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_UNIFORM_READ_BIT;
    }
    m.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    m.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    m.buffer = buf;
    m.offset = 0;
    m.size = VK_WHOLE_SIZE;
    VkDependencyInfo di{VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    di.bufferMemoryBarrierCount = 1;
    di.pBufferMemoryBarriers = &m;
    f.vkCmdPipelineBarrier2(c, &di);
}

void uploadBuffer(Buffer &b, VkDeviceSize offset, const void *data, size_t bytes, VkCommandBuffer into)
{
    if (!S.on || !b.buffer || !data || bytes == 0 || offset + bytes > b.size)
        return;
    VkCommandBuffer c = into;
    VkBuffer src = VK_NULL_HANDLE;
    VkDeviceSize srcOffset = 0;
    if (into)
    {
        const Slice s = stream(bytes, 16);
        if (!s.ptr)
            return;
        std::memcpy(s.ptr, data, bytes);
        src = s.buffer;
        srcOffset = s.offset;
    }
    else
    {
        openUploads();
        Slot &s = S.slots[S.slot];
        Buffer st;
        if (!makeBuffer(st, bytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true))
            return;
        std::memcpy(st.mem.mapped, data, bytes);
        s.staging.push_back(st);
        c = s.up;
        src = st.buffer;
    }
    bufferBarrier(c, b.buffer, true);
    const VkBufferCopy r{srcOffset, offset, bytes};
    f.vkCmdCopyBuffer(c, src, b.buffer, 1, &r);
    bufferBarrier(c, b.buffer, false);
}

Stats stats() { return S.stats; }
} // namespace ps2x::vk
