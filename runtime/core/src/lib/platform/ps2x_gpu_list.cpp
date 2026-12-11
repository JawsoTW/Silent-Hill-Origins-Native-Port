// ps2x_gpu_list.cpp (port 6600): see ps2x_gpu_list.h. The only file with the platform calls for finding the chips
// (Windows: DXGI; Linux: /sys/class/drm + libvulkan's device names) and for making the chosen one the one used.
#include "ps2x_gpu_list.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <mutex>

#if defined(PLATFORM_VITA) || defined(__vita__) || defined(__ANDROID__)
#define PS2X_GPU_LIST_NONE 1 // one chip, nothing to choose: an empty list
#endif

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dxgi1_6.h>
#elif !defined(PS2X_GPU_LIST_NONE)
#include <dlfcn.h>
#endif

namespace fs = std::filesystem;

namespace ps2x::gpu
{
namespace
{
    std::string hex4(uint32_t v)
    {
        char b[16];
        std::snprintf(b, sizeof b, "%04x", v & 0xFFFFu);
        return b;
    }
    std::string trim(std::string s)
    {
        while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back())))
            s.pop_back();
        size_t i = 0;
        while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i])))
            ++i;
        return s.substr(i);
    }

    // the in-game menu's name: (R) / (TM) / "GeForce" / a last "GPU" taken out, upper case
    std::string shortName(const std::string &name)
    {
        std::string s = name;
        for (const char *cut : {"(R)", "(r)", "(TM)", "(tm)", "GeForce ", "Corporation "})
            for (size_t at; (at = s.find(cut)) != std::string::npos;)
                s.erase(at, std::strlen(cut));
        s = trim(s);
        if (s.size() > 4 && s.compare(s.size() - 4, 4, " GPU") == 0)
            s.resize(s.size() - 4);
        std::string out;
        for (char ch : s)
            if (!(ch == ' ' && !out.empty() && out.back() == ' '))
                out += static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        return trim(out);
    }

    // keys ("vvvv:dddd:n") and menu names once the list is in its final order
    void finish(std::vector<Chip> &chips)
    {
        std::map<std::string, int> seenId, seenName;
        for (Chip &c : chips)
        {
            const std::string id = hex4(c.vendor) + ":" + hex4(c.device);
            c.key = id + ":" + std::to_string(seenId[id]++);
            if (c.name.empty())
                c.name = "GPU " + id;
        }
        std::map<std::string, int> total;
        for (const Chip &c : chips)
            ++total[c.name];
        for (Chip &c : chips)
        {
            const std::string n = total[c.name] > 1 ? " (" + std::to_string(++seenName[c.name]) + ")" : std::string();
            c.shown = c.name + n;
            c.menuName = shortName(c.name) + n;
        }
    }

#if defined(_WIN32)
    std::string utf8(const wchar_t *w)
    {
        const int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
        if (n <= 1)
            return {};
        std::string s(static_cast<size_t>(n - 1), '\0');
        WideCharToMultiByte(CP_UTF8, 0, w, -1, s.data(), n, nullptr, nullptr);
        return s;
    }

    std::vector<Chip> findChips()
    {
        std::vector<Chip> out;
        HMODULE dx = LoadLibraryW(L"dxgi.dll");
        if (!dx)
            return out;
        using CreateFn = HRESULT(WINAPI *)(REFIID, void **);
        const auto create = reinterpret_cast<CreateFn>(reinterpret_cast<void *>(GetProcAddress(dx, "CreateDXGIFactory1")));
        IDXGIFactory1 *f = nullptr;
        if (!create || FAILED(create(__uuidof(IDXGIFactory1), reinterpret_cast<void **>(&f))) || !f)
            return out;
        IDXGIFactory6 *f6 = nullptr;
        if (FAILED(f->QueryInterface(__uuidof(IDXGIFactory6), reinterpret_cast<void **>(&f6))))
            f6 = nullptr;
        auto add = [&](IDXGIAdapter1 *a)
        {
            DXGI_ADAPTER_DESC1 d{};
            if (SUCCEEDED(a->GetDesc1(&d)) && !(d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) && !(d.VendorId == 0x1414u && d.DeviceId == 0x8Cu))
            {
                const uint64_t luid = (static_cast<uint64_t>(static_cast<uint32_t>(d.AdapterLuid.HighPart)) << 32) | d.AdapterLuid.LowPart;
                if (std::none_of(out.begin(), out.end(), [&](const Chip &c) { return c.luid == luid; }))
                {
                    Chip c;
                    c.name = trim(utf8(d.Description));
                    c.vendor = d.VendorId;
                    c.device = d.DeviceId;
                    c.subsys = d.SubSysId;
                    c.luid = luid;
                    out.push_back(c);
                }
            }
            a->Release();
        };
        IDXGIAdapter1 *a = nullptr;
        if (f6)
        {
            for (UINT i = 0; SUCCEEDED(f6->EnumAdapterByGpuPreference(i, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, __uuidof(IDXGIAdapter1), reinterpret_cast<void **>(&a))); ++i)
                add(a);
            // the power-saving chip: the first of the minimum-power order, when that isn't the fastest one
            if (out.size() > 1 && SUCCEEDED(f6->EnumAdapterByGpuPreference(0, DXGI_GPU_PREFERENCE_MINIMUM_POWER, __uuidof(IDXGIAdapter1), reinterpret_cast<void **>(&a))))
            {
                DXGI_ADAPTER_DESC1 d{};
                if (SUCCEEDED(a->GetDesc1(&d)))
                {
                    const uint64_t luid = (static_cast<uint64_t>(static_cast<uint32_t>(d.AdapterLuid.HighPart)) << 32) | d.AdapterLuid.LowPart;
                    for (size_t i = 1; i < out.size(); ++i)
                        out[i].lowPower = out[i].luid == luid;
                }
                a->Release();
            }
            f6->Release();
        }
        else
            for (UINT i = 0; f->EnumAdapters1(i, &a) != DXGI_ERROR_NOT_FOUND; ++i)
                add(a);
        f->Release();
        return out;
    }

    const wchar_t *kPrefKey = L"Software\\Microsoft\\DirectX\\UserGpuPreferences";

    std::wstring fullPath(const fs::path &exe)
    {
        wchar_t buf[32768];
        const DWORD n = GetFullPathNameW(exe.wstring().c_str(), 32768u, buf, nullptr);
        return n > 0u && n < 32768u ? std::wstring(buf, n) : exe.wstring();
    }

    // the tokens we write for a chip ("" = none: auto with one chip)
    std::string tokensFor(const Chip *chip)
    {
        const std::vector<Chip> &all = list();
        if (!chip || all.size() < 2)
            return {};
        if (chip == &all[0])
            return "GpuPreference=2;"; // high performance
        if (chip->lowPower)
            return "GpuPreference=1;"; // power saving
        char b[96]; // Windows 11's "specific GPU": VendorId&DeviceId&SubSysId, upper-case hex
        std::snprintf(b, sizeof b, "SpecificAdapter=%04X&%04X&%X;GpuPreference=1073741824;", chip->vendor, chip->device, chip->subsys);
        return b;
    }

    // value with our tokens (GpuPreference / SpecificAdapter) swapped for ours; every other token kept in its place
    std::string withTokens(const std::string &value, const std::string &ours)
    {
        std::string kept;
        size_t at = 0;
        while (at < value.size())
        {
            size_t end = value.find(';', at);
            if (end == std::string::npos)
                end = value.size();
            const std::string t = value.substr(at, end - at);
            if (!t.empty() && t.rfind("GpuPreference=", 0) != 0 && t.rfind("SpecificAdapter=", 0) != 0)
                kept += t + ";";
            at = end + 1;
        }
        return ours + kept;
    }
#elif defined(PS2X_GPU_LIST_NONE)
    std::vector<Chip> findChips() { return {}; }
#else
    std::string readLine(const fs::path &p)
    {
        std::ifstream in(p);
        std::string s;
        std::getline(in, s);
        return trim(s);
    }
    uint32_t readHex(const fs::path &p) { return static_cast<uint32_t>(std::strtoul(readLine(p).c_str(), nullptr, 16)); }

    // a chip's name from pci.ids when Vulkan has none: "NVIDIA AD104M [GeForce RTX 4080 Max-Q / Mobile]" -> the part
    // in brackets after the vendor's first word
    std::string pciIdsName(uint32_t vendor, uint32_t device)
    {
        for (const char *file : {"/usr/share/hwdata/pci.ids", "/usr/share/misc/pci.ids", "/usr/share/pci.ids"})
        {
            std::ifstream in(file);
            if (!in)
                continue;
            const std::string v = hex4(vendor), d = hex4(device);
            std::string line, vendorName;
            bool inVendor = false;
            while (std::getline(in, line))
            {
                if (line.empty() || line[0] == '#')
                    continue;
                if (line[0] != '\t')
                {
                    if (inVendor)
                        break;
                    inVendor = line.rfind(v + "  ", 0) == 0;
                    if (inVendor)
                        vendorName = trim(line.substr(6));
                }
                else if (inVendor && line.size() > 1 && line[1] != '\t' && line.rfind("\t" + d + "  ", 0) == 0)
                {
                    std::string n = trim(line.substr(7));
                    const size_t lb = n.find('['), rb = n.rfind(']');
                    if (lb != std::string::npos && rb != std::string::npos && rb > lb)
                        n = n.substr(lb + 1, rb - lb - 1);
                    std::string first = vendorName.substr(0, vendorName.find(' '));
                    if (first == "Advanced")
                        first = "AMD";
                    return first + " " + n;
                }
            }
        }
        return {};
    }

    // libvulkan's names and kinds (1 integrated, 2 discrete, 4 CPU) by vendor:device, in its order; loaded and let go
    // again. Only the start of VkPhysicalDeviceProperties is read (apiVersion, driverVersion, vendorID, deviceID,
    // deviceType, deviceName[256]), which is the same in every Vulkan version.
    struct VkSeen
    {
        uint32_t vendor, device, type;
        std::string name;
    };
    std::vector<VkSeen> vulkanDevices()
    {
        std::vector<VkSeen> out;
        void *lib = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);
        if (!lib)
            return out;
        using PFN = void (*)();
        using GetInstanceProc = PFN (*)(void *, const char *);
        const auto gip = reinterpret_cast<GetInstanceProc>(dlsym(lib, "vkGetInstanceProcAddr"));
        struct InstanceInfo
        {
            uint32_t sType = 1; // VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO
            const void *pNext = nullptr;
            uint32_t flags = 0;
            const void *app = nullptr;
            uint32_t layers = 0;
            const char *const *layerNames = nullptr;
            uint32_t exts = 0;
            const char *const *extNames = nullptr;
        } info;
        void *inst = nullptr;
        using Create = int32_t (*)(const InstanceInfo *, const void *, void **);
        const auto create = gip ? reinterpret_cast<Create>(gip(nullptr, "vkCreateInstance")) : nullptr;
        if (create && create(&info, nullptr, &inst) == 0 && inst)
        {
            using Enum = int32_t (*)(void *, uint32_t *, void **);
            using Props = void (*)(void *, void *);
            using Destroy = void (*)(void *, const void *);
            const auto en = reinterpret_cast<Enum>(gip(inst, "vkEnumeratePhysicalDevices"));
            const auto props = reinterpret_cast<Props>(gip(inst, "vkGetPhysicalDeviceProperties"));
            const auto destroy = reinterpret_cast<Destroy>(gip(inst, "vkDestroyInstance"));
            uint32_t n = 0;
            if (en && props && en(inst, &n, nullptr) == 0 && n > 0 && n < 64)
            {
                std::vector<void *> devs(n);
                if (en(inst, &n, devs.data()) >= 0)
                    for (uint32_t i = 0; i < n; ++i)
                    {
                        alignas(16) unsigned char p[4096] = {}; // the real struct is under 1 KB
                        props(devs[i], p);
                        VkSeen s{};
                        std::memcpy(&s.vendor, p + 8, 4);
                        std::memcpy(&s.device, p + 12, 4);
                        std::memcpy(&s.type, p + 16, 4);
                        s.name = trim(std::string(reinterpret_cast<const char *>(p + 20), strnlen(reinterpret_cast<const char *>(p + 20), 256)));
                        out.push_back(s);
                    }
            }
            if (destroy)
                destroy(inst, nullptr);
        }
        dlclose(lib);
        return out;
    }

    std::vector<Chip> findChips()
    {
        std::vector<Chip> out;
        std::error_code ec;
        const char *root = std::getenv("PS2X_6600_DRM_DIR"); // tests only: a made-up /sys/class/drm
        for (const auto &e : fs::directory_iterator(root && *root ? root : "/sys/class/drm", ec))
        {
            const std::string n = e.path().filename().string();
            if (n.rfind("card", 0) != 0 || n.find('-') != std::string::npos) // card0, not card0-eDP-1
                continue;
            const fs::path dev = e.path() / "device";
            const uint32_t cls = readHex(dev / "class");
            if (cls != 0 && (cls >> 16) != 0x03) // a display controller
                continue;
            Chip c;
            c.vendor = readHex(dev / "vendor");
            c.device = readHex(dev / "device");
            c.subsys = readHex(dev / "subsystem_device");
            c.pci = fs::canonical(dev, ec).filename().string();
            c.driver = fs::read_symlink(dev / "driver", ec).filename().string();
            c.primary = readLine(dev / "boot_vga") == "1";
            if (c.vendor == 0 || std::any_of(out.begin(), out.end(), [&](const Chip &o) { return !c.pci.empty() && o.pci == c.pci; }))
                continue;
            out.push_back(c);
        }
        std::sort(out.begin(), out.end(), [](const Chip &a, const Chip &b) { return a.pci < b.pci; });
        // names (and integrated / discrete) from Vulkan, matched by vendor:device in order
        std::vector<VkSeen> vk = vulkanDevices();
        std::vector<uint32_t> kind(out.size(), 0);
        for (size_t i = 0; i < out.size(); ++i)
            for (VkSeen &s : vk)
                if (s.type != 4 && s.vendor == out[i].vendor && s.device == out[i].device && !s.name.empty())
                {
                    out[i].name = s.name;
                    kind[i] = s.type;
                    s.name.clear(); // used
                    break;
                }
        for (size_t i = 0; i < out.size(); ++i)
        {
            if (out[i].name.empty())
                out[i].name = pciIdsName(out[i].vendor, out[i].device);
            out[i].lowPower = out.size() > 1 && (kind[i] == 1 || (kind[i] == 0 && out[i].vendor == 0x8086u && out[i].primary));
        }
        // fastest first: discrete before integrated, then the one without the screen (a laptop's separate card)
        std::vector<size_t> order(out.size());
        for (size_t i = 0; i < order.size(); ++i)
            order[i] = i;
        std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b)
                         {
                             const int ra = (kind[a] == 2 ? 0 : out[a].lowPower ? 2 : 1) * 2 + (out[a].primary ? 1 : 0);
                             const int rb = (kind[b] == 2 ? 0 : out[b].lowPower ? 2 : 1) * 2 + (out[b].primary ? 1 : 0);
                             return ra < rb;
                         });
        std::vector<Chip> sorted;
        for (size_t i : order)
            sorted.push_back(out[i]);
        return sorted;
    }

    bool setIfUnset(const char *name, const std::string &value, std::vector<std::string> &log)
    {
        if (const char *had = std::getenv(name); had && *had)
        {
            log.push_back(std::string("  ") + name + " already set to " + had + " (kept)");
            return false;
        }
        setenv(name, value.c_str(), 1);
        log.push_back(std::string("  ") + name + "=" + value);
        return true;
    }
#endif
}

const std::vector<Chip> &list()
{
    static std::once_flag once;
    static std::vector<Chip> chips;
    std::call_once(once, []
                   {
                       chips = findChips();
                       finish(chips);
                   });
    return chips;
}

const Chip *fastest()
{
    const std::vector<Chip> &all = list();
    return all.empty() ? nullptr : &all[0];
}

const Chip *find(const std::string &value, std::string *why)
{
    std::string v;
    for (char ch : value)
        if (!std::isspace(static_cast<unsigned char>(ch)))
            v += static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    if (v.empty() || v == "auto")
        return nullptr;
    for (const Chip &c : list())
        if (c.key == v)
            return &c;
    // the same chip with another number (one of two taken out): the first of that vendor:device
    if (v.size() >= 9)
        for (const Chip &c : list())
            if (c.key.compare(0, 9, v, 0, 9) == 0)
                return &c;
    if (why)
        *why = "the GPU saved in sho_pc.ini (" + value + ") isn't in this PC any more: AUTOMATIC used";
    return nullptr;
}

const char *apiKey(Api a)
{
    static const char *k[] = {"opengl", "d3d9", "vulkan", "d3d12"};
    return k[static_cast<int>(a) % 4];
}
const char *apiName(Api a)
{
    static const char *k[] = {"OPENGL", "DIRECTX 9", "VULKAN", "DIRECTX 12"};
    return k[static_cast<int>(a) % 4];
}
Api apiFromKey(const std::string &key)
{
    std::string k;
    for (char ch : key)
        if (!std::isspace(static_cast<unsigned char>(ch)))
            k += static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    // port 8500: DIRECTX 12 is no longer a choice (12-10: no advantage over VULKAN): a saved d3d12 draws with
    // VULKAN, the same SDL_GPU drawing it was closest to (PS2X_8500_DX12=1 brings DIRECTX 12 back for a test)
    if (k == "d3d12" && !apiOnThisSystem(Api::Direct3D12))
        return Api::Vulkan;
    for (int i = 0; i < static_cast<int>(Api::Count); ++i)
        if (k == apiKey(static_cast<Api>(i)))
            return apiOnThisSystem(static_cast<Api>(i)) ? static_cast<Api>(i) : Api::OpenGL;
    return Api::OpenGL;
}
bool apiOnThisSystem(Api a)
{
#if defined(_WIN32)
    if (a == Api::Direct3D12) // port 8500: off the RENDERER lists (launcher + PC SETTINGS) unless PS2X_8500_DX12=1
    {
        const char *on = std::getenv("PS2X_8500_DX12");
        return on && on[0] == '1';
    }
    return a != Api::Count;
#else
    return a == Api::OpenGL || a == Api::Vulkan;
#endif
}
bool apiReady(Api a)
{
    // port 6622: VULKAN (the game's drawing answered on SDL_GPU). Port 6627: DIRECTX 12 the same way (Windows only:
    // apiOnThisSystem). Later ports add theirs here
#if defined(_WIN32)
    if (a == Api::Direct3D9) // port 6650: DIRECTX 9 (our own layer on Direct3D 9, ps2x_gpu9.cpp)
    {
        const char *off = std::getenv("PS2X_6650_OFF");
        return !(off && off[0] == '1');
    }
#endif
    return a == Api::OpenGL || a == Api::Vulkan || a == Api::Direct3D12;
}

bool off()
{
    const char *e = std::getenv("PS2X_6600_OFF");
    return e && *e && *e != '0';
}

std::string windowsPreference(const fs::path &exe)
{
#if defined(_WIN32)
    HKEY k = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kPrefKey, 0, KEY_QUERY_VALUE, &k) != ERROR_SUCCESS)
        return {};
    wchar_t buf[1024];
    DWORD type = 0, size = sizeof buf - sizeof(wchar_t);
    const std::wstring name = fullPath(exe);
    std::string out;
    if (RegQueryValueExW(k, name.c_str(), nullptr, &type, reinterpret_cast<BYTE *>(buf), &size) == ERROR_SUCCESS && type == REG_SZ)
    {
        buf[size / sizeof(wchar_t)] = L'\0';
        out = utf8(buf);
    }
    RegCloseKey(k);
    return out;
#else
    (void)exe;
    return {};
#endif
}

bool setWindowsPreference(const fs::path &exe, const Chip *chip, std::string &why)
{
#if defined(_WIN32)
    const std::string now = windowsPreference(exe);
    const std::string want = withTokens(now, tokensFor(chip));
    if (want == now)
        return true;
    HKEY k = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kPrefKey, 0, nullptr, 0, KEY_QUERY_VALUE | KEY_SET_VALUE, nullptr, &k, nullptr) != ERROR_SUCCESS)
    {
        why = "couldn't open Windows' graphics settings in the registry";
        return false;
    }
    const std::wstring name = fullPath(exe);
    LONG r;
    if (want.empty())
        r = RegDeleteValueW(k, name.c_str());
    else
    {
        const int n = MultiByteToWideChar(CP_UTF8, 0, want.c_str(), -1, nullptr, 0);
        std::wstring w(static_cast<size_t>(n > 0 ? n : 1), L'\0');
        MultiByteToWideChar(CP_UTF8, 0, want.c_str(), -1, w.data(), n);
        r = RegSetValueExW(k, name.c_str(), 0, REG_SZ, reinterpret_cast<const BYTE *>(w.c_str()), static_cast<DWORD>(w.size() * sizeof(wchar_t)));
    }
    RegCloseKey(k);
    if (r != ERROR_SUCCESS && !(want.empty() && r == ERROR_FILE_NOT_FOUND))
    {
        why = "couldn't change Windows' graphics setting for the game (error " + std::to_string(r) + ")";
        return false;
    }
    return true;
#else
    (void)exe;
    (void)chip;
    (void)why;
    return true;
#endif
}

bool setThisProgramsPreference(const Chip *chip, std::string &why)
{
#if defined(_WIN32)
    wchar_t buf[32768];
    const DWORD n = GetModuleFileNameW(nullptr, buf, 32768u);
    if (n == 0u || n >= 32768u)
    {
        why = "couldn't find the game's own path";
        return false;
    }
    return setWindowsPreference(fs::path(std::wstring(buf, n)), chip, why);
#else
    (void)chip;
    (void)why;
    return true;
#endif
}

bool applyBeforeWindow(const std::string &value, Api api, std::vector<std::string> &log)
{
    const std::vector<Chip> &all = list();
    log.push_back("[gpu] port 6600: " + std::to_string(all.size()) + " graphics chip(s) found");
    for (const Chip &c : all)
        log.push_back("  " + c.key + "  " + c.name + (c.lowPower ? "  (power saving)" : "") + (c.pci.empty() ? "" : "  pci " + c.pci) +
                      (c.driver.empty() ? "" : "  driver " + c.driver) + (c.primary ? "  (screen)" : ""));
    if (off())
    {
        log.push_back("  PS2X_6600_OFF=1: no GPU choice applied");
        return false;
    }
    std::string why;
    const Chip *chip = find(value, &why);
    if (!why.empty())
        log.push_back("  " + why);
    const Chip *use = chip ? chip : fastest();
    log.push_back(std::string("  GPU ") + (chip ? "chosen: " : "AUTOMATIC: ") + (use ? use->name : "none found") + ", renderer " + apiName(api));
    if (!use || all.size() < 2)
        return false; // one chip (the Ally, most desktops): nothing to choose
#if defined(_WIN32)
    wchar_t buf[32768];
    const DWORD n = GetModuleFileNameW(nullptr, buf, 32768u);
    if (n == 0u || n >= 32768u)
        return false;
    const fs::path exe(std::wstring(buf, n));
    const std::string before = windowsPreference(exe);
    if (!setWindowsPreference(exe, use, why)) // AUTOMATIC: the fastest chip (GpuPreference=2)
        log.push_back("  " + why);
    const std::string after = windowsPreference(exe);
    if (after != before)
    {
        log.push_back("  Windows graphics setting for sho.exe: \"" + before + "\" -> \"" + after + "\"");
        return true;
    }
    log.push_back("  Windows graphics setting for sho.exe: \"" + after + "\" (unchanged)");
    return false;
#elif defined(PS2X_GPU_LIST_NONE)
    return false;
#else
    if (use->primary)
    {
        // the chip the screen is on: what OpenGL uses without help; Vulkan told too
        if (api == Api::Vulkan)
            setIfUnset("MESA_VK_DEVICE_SELECT", hex4(use->vendor) + ":" + hex4(use->device), log);
        return false;
    }
    if (use->driver == "nvidia")
    {
        setIfUnset("__NV_PRIME_RENDER_OFFLOAD", "1", log);
        setIfUnset("__GLX_VENDOR_LIBRARY_NAME", "nvidia", log);
        setIfUnset("__VK_LAYER_NV_optimus", "NVIDIA_only", log);
    }
    else
    {
        std::string tag = "pci-" + use->pci;
        std::replace(tag.begin(), tag.end(), ':', '_');
        std::replace(tag.begin(), tag.end(), '.', '_');
        setIfUnset("DRI_PRIME", use->pci.empty() ? std::string("1") : tag, log);
        setIfUnset("MESA_VK_DEVICE_SELECT", hex4(use->vendor) + ":" + hex4(use->device) + "!", log);
    }
    return false;
#endif
}
}
