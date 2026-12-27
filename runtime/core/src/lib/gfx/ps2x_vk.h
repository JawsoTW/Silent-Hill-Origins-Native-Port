// port 8501: RENDERER VULKAN, native. The Vulkan device, the window's swapchain and the frame loop that the drawing
// layer's Vulkan backend (and later librw's Vulkan driver and ps2x_librw_draw.cpp's Vulkan side) draw with. No
// OpenGL and no SDL_GPU in between: one device on the chosen GPU, 2 frames in flight, Vulkan 1.3 (dynamic rendering,
// synchronization2), memory taken from the driver in big blocks and shared out here, a per-frame ring for streamed
// vertices and uniforms, and an on-disk pipeline cache checked against the GPU and driver before it is used.
// Vulkan functions come through SDL (SDL_Vulkan_GetVkGetInstanceProcAddr): nothing new to ship in build\pc.
#pragma once
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include <cstdint>
#include <string>

struct SDL_Window;

namespace ps2x::vk
{
// every Vulkan function this backend uses (loaded at start)
#define PS2X_VK_INSTANCE_FNS(X)                                                                                        \
    X(vkDestroyInstance) X(vkEnumeratePhysicalDevices) X(vkGetPhysicalDeviceProperties) X(vkGetPhysicalDeviceProperties2) \
    X(vkGetPhysicalDeviceFeatures2) X(vkGetPhysicalDeviceQueueFamilyProperties) X(vkGetPhysicalDeviceMemoryProperties)   \
    X(vkGetPhysicalDeviceFormatProperties) X(vkCreateDevice) X(vkGetDeviceProcAddr) X(vkDestroySurfaceKHR)               \
    X(vkGetPhysicalDeviceSurfaceSupportKHR) X(vkGetPhysicalDeviceSurfaceCapabilitiesKHR)                                \
    X(vkGetPhysicalDeviceSurfaceFormatsKHR) X(vkGetPhysicalDeviceSurfacePresentModesKHR)                                \
    X(vkEnumerateDeviceExtensionProperties)
#define PS2X_VK_DEVICE_FNS(X)                                                                                          \
    X(vkDestroyDevice) X(vkGetDeviceQueue) X(vkDeviceWaitIdle) X(vkCreateSwapchainKHR) X(vkDestroySwapchainKHR)         \
    X(vkGetSwapchainImagesKHR) X(vkAcquireNextImageKHR) X(vkQueuePresentKHR) X(vkQueueSubmit2) X(vkCreateImageView)     \
    X(vkDestroyImageView) X(vkCreateImage) X(vkDestroyImage) X(vkCreateBuffer) X(vkDestroyBuffer)                       \
    X(vkGetImageMemoryRequirements) X(vkGetBufferMemoryRequirements) X(vkAllocateMemory) X(vkFreeMemory)               \
    X(vkBindImageMemory) X(vkBindBufferMemory) X(vkMapMemory) X(vkUnmapMemory) X(vkCreateCommandPool)                   \
    X(vkDestroyCommandPool) X(vkResetCommandPool) X(vkAllocateCommandBuffers) X(vkBeginCommandBuffer)                   \
    X(vkEndCommandBuffer) X(vkCreateFence) X(vkDestroyFence) X(vkWaitForFences) X(vkResetFences) X(vkCreateSemaphore)  \
    X(vkDestroySemaphore) X(vkCreateSampler) X(vkDestroySampler) X(vkCreatePipelineCache) X(vkDestroyPipelineCache)    \
    X(vkGetPipelineCacheData) X(vkCreateShaderModule) X(vkDestroyShaderModule) X(vkCreateGraphicsPipelines)            \
    X(vkDestroyPipeline) X(vkCreatePipelineLayout) X(vkDestroyPipelineLayout) X(vkCreateDescriptorSetLayout)           \
    X(vkDestroyDescriptorSetLayout) X(vkCreateDescriptorPool) X(vkDestroyDescriptorPool) X(vkResetDescriptorPool)      \
    X(vkAllocateDescriptorSets) X(vkUpdateDescriptorSets) X(vkCmdPipelineBarrier2) X(vkCmdBeginRendering)              \
    X(vkCmdEndRendering) X(vkCmdBindPipeline) X(vkCmdBindDescriptorSets) X(vkCmdBindVertexBuffers) X(vkCmdBindVertexBuffers2)                     \
    X(vkCmdBindIndexBuffer) X(vkCmdDraw) X(vkCmdDrawIndexed) X(vkCmdSetViewport) X(vkCmdSetScissor) X(vkCmdSetDepthBias)                    \
    X(vkCmdPushConstants) X(vkCmdCopyBufferToImage) X(vkCmdCopyImageToBuffer) X(vkCmdCopyImage) X(vkCmdBlitImage)      \
    X(vkCmdClearColorImage) X(vkCmdClearAttachments) X(vkCmdCopyBuffer) X(vkFlushMappedMemoryRanges)                 \
    X(vkCmdSetCullMode) X(vkCmdSetFrontFace) X(vkCmdSetDepthTestEnable) X(vkCmdSetDepthWriteEnable)                    \
    X(vkCmdSetDepthCompareOp) X(vkCmdSetDepthBiasEnable) /* (port 9999m: Vulkan 1.3's own) */                       \
    X(vkCreateQueryPool) X(vkDestroyQueryPool) X(vkGetQueryPoolResults) X(vkCmdResetQueryPool) X(vkCmdBeginQuery)      \
    X(vkCmdEndQuery) X(vkCmdWriteTimestamp) /* (port 10500: occlusion counts and timestamps) */

struct Fns
{
#define PS2X_VK_DECL(n) PFN_##n n = nullptr;
    PFN_vkGetInstanceProcAddr vkGetInstanceProcAddr = nullptr;
    PFN_vkCreateInstance vkCreateInstance = nullptr;
    PFN_vkEnumerateInstanceVersion vkEnumerateInstanceVersion = nullptr;
    PS2X_VK_INSTANCE_FNS(PS2X_VK_DECL)
    PS2X_VK_DEVICE_FNS(PS2X_VK_DECL)
#undef PS2X_VK_DECL
};
extern Fns f; // (ps2x::vk::f.vkCmdDraw(...))

struct Options
{
    bool vsync = true;
    // the GPU line's choice (sho_pc.ini gpu=): vendor + device id + which one of that chip; 0/0 = AUTOMATIC
    uint32_t vendor = 0, device = 0;
    int index = 0;
    uint64_t luid = 0;            // Windows: the adapter's LUID when known (wins over vendor/device)
    std::string pipelineCacheFile; // "" = no disk cache
    bool validation = false;       // PS2X_8501_VALIDATE=1: Khronos validation layer when installed (logs to stderr)
};

// the device on the window; false (and why on stderr, "[vk] port 8501: ...") when Vulkan can't start
bool start(SDL_Window *window, const Options &o);
bool running();
void stop(); // (waits for the GPU; saves the pipeline cache)

VkDevice device();
VkPhysicalDevice physicalDevice();
VkQueue queue();
uint32_t queueFamily();
VkPipelineCache pipelineCache();
// port 10529: VK_EXT_graphics_pipeline_library is on (a program's shaders built once, joined per draw setting quickly)
bool gpl10529();
// port 10529: a pipeline took long to make: the driver's pipeline cache is saved to disk at the next frame (not only at exit)
void cacheDirty10529();
const VkPhysicalDeviceProperties &properties();
const char *gpuName();

// ---- frames ----
constexpr int kFramesInFlight = 3; // (array size; port 10508: 3 frames in flight, 2 with PS2X_10508_OFF=1)
int framesInFlight();               // frames in flight this run (2 or 3)
// waits for this slot's previous frame, gets the next window picture. false: nothing to draw this time (window
// minimised / swapchain being remade); call again next frame
bool beginFrame();
VkCommandBuffer cmd();       // the frame's command buffer (recording between beginFrame and endFrame)
VkImage windowImage();       // the window picture this frame draws to (layout: COLOR_ATTACHMENT_OPTIMAL after beginFrame)
VkImageView windowView();
VkFormat windowFormat();
VkExtent2D windowExtent();
uint64_t frameNumber();      // counts up from 1 at each beginFrame
int frameSlot();             // 0 .. framesInFlight()-1
void endFrame();             // submit + present (the window picture goes to PRESENT_SRC)
// the frame's work so far run on the GPU and waited for (a read-back needs it); the frame goes on, same window picture
void flushFrame();
bool inFrame();
void setVsync(bool on);      // (from the next frame)
void windowResized();        // the swapchain is remade at the next beginFrame

// ---- memory ----
struct Alloc
{
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkDeviceSize offset = 0, size = 0;
    void *mapped = nullptr; // host-visible memory only
    int block = -1;
};
// GPU-only memory (textures, kept geometry) or host-visible (staging, streams); big blocks shared out
bool allocFor(const VkMemoryRequirements &req, bool hostVisible, Alloc &out);
void freeAlloc(Alloc &a);
// an image / buffer with its memory (freeImage / freeBuffer give them back after the GPU is done with them)
struct Image
{
    VkImage image = VK_NULL_HANDLE;
    VkImageView view = VK_NULL_HANDLE;
    Alloc mem;
    VkFormat format = VK_FORMAT_UNDEFINED;
    uint32_t width = 0, height = 0, levels = 1;
    uint32_t layers = 1; // port 8502: a texture array's layers
    bool arrayed = false;
    VkImageLayout layout = VK_IMAGE_LAYOUT_UNDEFINED; // as last left by our command buffers
    VkDeviceSize vram10509 = 0; // port 10509: bytes this picture added to the renderer base's VRAM count (0: not counted)
};
// port 10509: every picture made here is counted in the renderer base's VRAM total (pxrVramAdd), so the count is whole
// on native VULKAN (the drawing layer's own 2D pictures, targets, the window's depth, copies) - except those the base's
// OpenGL front end counts itself (its texCreate brackets makeImage with vramSkip10509(true)). PS2X_10509_OFF=1: as before
void vramSkip10509(bool skip);
bool makeImage(Image &out, VkFormat fmt, uint32_t w, uint32_t h, uint32_t levels, VkImageUsageFlags usage, uint32_t arrayLayers = 0); // (0: plain 2D)
void freeImage(Image &img); // (deferred until the frames using it are done)
struct Buffer
{
    VkBuffer buffer = VK_NULL_HANDLE;
    Alloc mem;
    VkDeviceSize size = 0;
};
bool makeBuffer(Buffer &out, VkDeviceSize size, VkBufferUsageFlags usage, bool hostVisible);
void freeBuffer(Buffer &b);
// anything else to destroy once the GPU no longer uses it (run after kFramesInFlight frames)
void later(void (*fn)(void *), void *arg);

// ---- streams ----
// bytes for this frame only (vertices, indices, uniforms): valid until this slot comes round again
struct Slice
{
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceSize offset = 0;
    void *ptr = nullptr;
};
Slice stream(VkDeviceSize size, VkDeviceSize align = 16);

// ---- uploads ----
// pixels into an image level (copied now into staging, recorded into the frame's command buffer before any drawing
// that frame; outside a frame: into a one-off command buffer, waited for)
void uploadImage(Image &img, uint32_t level, int32_t x, int32_t y, uint32_t w, uint32_t h, const void *pixels, size_t bytes, uint32_t layer = 0);
// bytes into a kept buffer (vertices, indices): with into = null as uploadImage (before the frame's drawing, or a
// one-off outside a frame); with into = the frame's command buffer (outside a render pass), in order, for a buffer the
// frame has already drawn from. Either way the GPU's earlier reads finish first and later vertex reads see the bytes
void uploadBuffer(Buffer &b, VkDeviceSize offset, const void *data, size_t bytes, VkCommandBuffer into = VK_NULL_HANDLE);
// layout change of a whole image (all levels), recorded into cmd
void transition(VkCommandBuffer c, Image &img, VkImageLayout to);

// statistics for the log / bench: memory taken from the driver, blocks, frames drawn
struct Stats
{
    uint64_t deviceBytes = 0, hostBytes = 0, streamPeak = 0;
    int blocks = 0;
    // port 10506: where a picture waits (sums since start; the caller takes differences)
    uint64_t frames = 0, slotWaitNs = 0, acquireNs = 0, submitNs = 0, presentNs = 0, flushes = 0, flushNs = 0;
};
Stats stats();
} // namespace ps2x::vk
