// ps2x_gpu_list.h (port 6600): the graphics chips this machine has, found when the game or the launcher starts, and
// the player's GPU choice (PC SETTINGS / launcher GPU line, sho_pc.ini gpu=) put to work before the window opens.
// Used by sho.exe and launcher.exe. Platform calls (DXGI, the Windows registry, /sys, libvulkan) stay in the .cpp.
//
// gpu= in sho_pc.ini: "auto" (the fastest chip; the default), or "vvvv:dddd:n" = PCI vendor id : device id : which
// one of that same chip (0 = first), so the choice survives driver updates and a chip's name changing.
// Only graphics chips are listed (a CPU without graphics never shows).
#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace ps2x::gpu
{
    struct Chip
    {
        std::string name;        // as the driver names it, e.g. "NVIDIA GeForce RTX 4080 Laptop GPU"
        std::string shown;       // name for the launcher ("(2)" added when two chips share a name)
        std::string menuName;    // short, upper-case, for the in-game PC SETTINGS ("NVIDIA RTX 4080 LAPTOP", "INTEL UHD GRAPHICS")
        std::string key;         // "vvvv:dddd:n", what gpu= stores
        uint32_t vendor = 0, device = 0, subsys = 0;
        uint64_t luid = 0;       // Windows: the adapter's LUID (what Vulkan / DirectX 12 pick by)
        std::string pci;         // Linux: "0000:01:00.0" ("" when unknown)
        std::string driver;      // Linux: the kernel driver (nvidia, amdgpu, i915, xe, nouveau...)
        bool lowPower = false;   // the chip Windows / Linux treats as the power-saving one (built into the CPU)
        bool primary = false;    // Linux: the chip the screen starts on (boot_vga)
    };

    // every chip, fastest first (Windows: DXGI's high-performance order; Linux: chips without the screen first,
    // which on a laptop is the separate card). Worked out once and kept.
    const std::vector<Chip> &list();
    // the chip gpu=<value> means: nullptr for auto, or when that chip isn't there any more (then why says so)
    const Chip *find(const std::string &value, std::string *why = nullptr);
    // the chip auto picks (the first of list(); nullptr when none was found)
    const Chip *fastest();

    // RENDERER (sho_pc.ini graphics_api=): which graphics API draws the game
    enum class Api : uint8_t { OpenGL, Direct3D9, Vulkan, Direct3D12, Count };
    const char *apiKey(Api a);   // "opengl", "d3d9", "vulkan", "d3d12"
    const char *apiName(Api a);  // "OPENGL", "DIRECTX 9", "VULKAN", "DIRECTX 12"
    Api apiFromKey(const std::string &key); // anything unknown: OpenGL
    bool apiOnThisSystem(Api a); // Linux: OpenGL, Vulkan. Windows: all four
    bool apiReady(Api a);        // built and working in this version (until its port lands, only OpenGL)

    // sho.exe, before the window and graphics start: makes the chosen chip (or auto's) the one the graphics driver
    // uses. Linux: PRIME offload / DRI_PRIME / MESA_VK_DEVICE_SELECT for this process (a variable the player set
    // already is kept). Windows: the OS's own per-app GPU setting for sho.exe (applies from the next start when it had
    // to change; returns true then). log: what was found and done, one line each.
    bool applyBeforeWindow(const std::string &value, Api api, std::vector<std::string> &log);

    // Windows' per-app GPU setting (HKCU\Software\Microsoft\DirectX\UserGpuPreferences, the value named after the
    // exe's full path) set to this chip, or (chip nullptr) our part of it taken out again. Windows' other settings in
    // the same value (HDR, windowed-game optimisations ...) are kept. Does nothing off Windows. false + why on error.
    bool setWindowsPreference(const std::filesystem::path &exe, const Chip *chip, std::string &why);
    // the same for the program that is running (sho.exe itself)
    bool setThisProgramsPreference(const Chip *chip, std::string &why);
    // the value Windows has for exe now ("" = none)
    std::string windowsPreference(const std::filesystem::path &exe);

    // test switch: PS2X_6600_OFF=1 = no GPU choice applied (Windows / drivers decide, as before 6600)
    bool off();
}
