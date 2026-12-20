// ps2x_debug_host.cpp (sho-origins-native port 6400): sho.exe's side of the optional debug tools
// (ps2x_debug_api.h, ps2x_debug_tools.h). Loads <exe folder>\debug\sho_debug.dll (Linux: debug/libsho_debug.so) when
// it is there, gives it the host table and keeps its tool table. Without the file the game runs as it always does
// and every debug tool is off: one log line says which.
#include "ps2x_debug_tools.h"

#include <cstdio>

// port 6405: the diagnostic report lines' stream (ps2x_debug_tools.h), in a release build too
std::FILE *ps2xDiagLog()
{
    if (ps2xDebugTools())
        return stderr;
#if defined(_WIN32)
    static std::FILE *const s_null = std::fopen("NUL", "w");
#else
    static std::FILE *const s_null = std::fopen("/dev/null", "w");
#endif
    return s_null ? s_null : stderr;
}

#if PS2X_DEBUG_TOOLS

#include "../platform/ps2x_dynlib.h"
#include "runtime/ps2_memory_constants.h"
#include "../gfx/ps2x_gfx.h" // port 6610: all drawing goes through the drawing layer
#include "../platform/ps2x_app.h" // port 6610: window, input, clock and sound device (raylib is behind these two now)
namespace gfx = ps2x::gfx;
namespace app = ps2x::app;

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <functional>
#include <string>
#include <system_error>

std::string ps2xUserDir();                    // ps2_runtime.cpp (0112)
std::string ps2xGuestNameText(uint32_t addr); // ps2x_names.cpp (0128): " (name+0x10)" or ""
extern void (*g_ps2xSpu2Tap)(int16_t left, int16_t right); // iop iop_spu2.cpp (3100)
extern bool g_ps2xIopDebugTools;                            // iop iop_spu2.cpp (port 6404)

bool g_ps2xDebugToolsOn = false;
const Ps2xDebugTools *g_ps2xDebugToolTable = nullptr;

namespace
{
    std::string g_userDir, g_logsDir;
    std::atomic<uint8_t *> g_rdram{nullptr};
    std::atomic<uint8_t *> g_gsMemory{nullptr};
    std::atomic<uint64_t> g_frames{0};
    std::function<uint64_t()> g_vsync;
    Ps2xDebugHost g_host{};

    void hostLog(const char *line)
    {
        if (!line)
            return;
        const size_t n = std::strlen(line);
        std::fprintf(stderr, "%s%s", line, n && line[n - 1] == '\n' ? "" : "\n");
    }
    const char *hostUserDir() { return g_userDir.c_str(); }
    const char *hostLogsDir() { return g_logsDir.c_str(); }
    int hostWriteLogFile(const char *name, const void *data, size_t size)
    {
        if (!name || (!data && size))
            return 0;
        const std::string full = g_logsDir + name;
        std::FILE *f = std::fopen(full.c_str(), "wb");
        if (!f)
            return 0;
        const bool ok = size == 0 || std::fwrite(data, 1, size, f) == size;
        return (std::fclose(f) == 0 && ok) ? 1 : 0;
    }
    const char *hostGetenv(const char *name) { return name ? std::getenv(name) : nullptr; }
    uint8_t *hostEeRam(uint32_t *size)
    {
        if (size)
            *size = g_ps2xRamBytes9711; // port 9714: 32 MB + the game heap in the window (9713)
        return g_rdram.load(std::memory_order_acquire);
    }
    uint8_t *hostIopRam(uint32_t *size)
    {
        if (size)
            *size = 0;
        return nullptr; // not reachable from here yet (no tool needs it)
    }
    uint8_t *hostGsMemory(uint32_t *size)
    {
        if (size)
            *size = 4u * 1024u * 1024u;
        return g_gsMemory.load(std::memory_order_acquire);
    }
    int hostReadGuest(uint32_t address, void *out, uint32_t size)
    {
        uint8_t *ram = g_rdram.load(std::memory_order_acquire);
        const uint32_t a = ps2xRamOff9711(address); // port 9714: the window (the game heap too)
        if (!ram || !out || size > g_ps2xRamBytes9711 || a > g_ps2xRamBytes9711 - size)
            return 0;
        std::memcpy(out, ram + a, size);
        return 1;
    }
    int hostWriteGuest(uint32_t address, const void *data, uint32_t size)
    {
        uint8_t *ram = g_rdram.load(std::memory_order_acquire);
        const uint32_t a = ps2xRamOff9711(address); // port 9714: the window (the game heap too)
        if (!ram || !data || size > g_ps2xRamBytes9711 || a > g_ps2xRamBytes9711 - size)
            return 0;
        std::memcpy(ram + a, data, size);
        return 1;
    }
    uint64_t hostFrameNumber() { return g_frames.load(std::memory_order_relaxed); }
    uint64_t hostVsyncCount() { return g_vsync ? g_vsync() : 0u; }
    const char *hostCurrentRoom() { return ""; }
    const char *hostGuestName(uint32_t pc, char *out, uint32_t outSize)
    {
        if (!out || outSize == 0u)
            return "";
        const std::string s = ps2xGuestNameText(pc);
        std::snprintf(out, outSize, "%s", s.c_str());
        return out;
    }
    void hostSetSoundTap(void (*tap)(int16_t, int16_t)) { g_ps2xSpu2Tap = tap; }
    int hostKeyDown(int key) { return app::IsKeyDown(key) ? 1 : 0; }
    int hostKeyPressed(int key) { return app::IsKeyPressed(key) ? 1 : 0; }
}

const char *ps2xDebugEnv(const char *name)
{
    return g_ps2xDebugToolsOn && name ? std::getenv(name) : nullptr;
}

void ps2xDebugToolsLoad()
{
    static bool s_done = false;
    if (s_done)
        return;
    s_done = true;
    g_userDir = ps2xUserDir();
    {
        std::error_code ec;
        const std::filesystem::path logs = std::filesystem::path(std::u8string(g_userDir.begin(), g_userDir.end())) / "logs";
        const std::u8string u = (logs / "").u8string();
        g_logsDir.assign(u.begin(), u.end());
        (void)ec;
    }
#if defined(_WIN32)
    const char *rel = "debug\\sho_debug.dll";
#else
    const char *rel = "debug/libsho_debug.so";
#endif
    const std::string path = g_userDir + rel;
    if (!ps2x::platform::fileExists(path))
    {
        std::fprintf(stderr, "[debug] no debug tools (%s not found)\n", rel);
        return;
    }
    std::string err;
    void *lib = ps2x::platform::loadLibrary(path, &err);
    auto init = reinterpret_cast<Ps2xShoDebugInitFn>(ps2x::platform::librarySymbol(lib, PS2X_DEBUG_INIT_NAME));
    if (!lib || !init)
    {
        std::fprintf(stderr, "[debug] no debug tools (%s could not be loaded: %s)\n", rel,
                     !lib ? err.c_str() : "no " PS2X_DEBUG_INIT_NAME);
        return;
    }
    g_host.version = PS2X_DEBUG_API_VERSION;
    g_host.size = sizeof(Ps2xDebugHost);
    g_host.log = hostLog;
    g_host.userDir = hostUserDir;
    g_host.logsDir = hostLogsDir;
    g_host.writeLogFile = hostWriteLogFile;
    g_host.getenv = hostGetenv;
    g_host.eeRam = hostEeRam;
    g_host.iopRam = hostIopRam;
    g_host.gsMemory = hostGsMemory;
    g_host.readGuest = hostReadGuest;
    g_host.writeGuest = hostWriteGuest;
    g_host.frameNumber = hostFrameNumber;
    g_host.vsyncCount = hostVsyncCount;
    g_host.currentRoom = hostCurrentRoom;
    g_host.guestName = hostGuestName;
    g_host.setSoundTap = hostSetSoundTap;
    g_host.keyDown = hostKeyDown;
    g_host.keyPressed = hostKeyPressed;
    const Ps2xDebugTools *t = init(&g_host);
    if (!t || t->version != PS2X_DEBUG_API_VERSION || t->size < sizeof(Ps2xDebugTools))
    {
        std::fprintf(stderr, "[debug] no debug tools (%s is version %u, sho.exe needs %u)\n", rel,
                     t ? t->version : 0u, PS2X_DEBUG_API_VERSION);
        return;
    }
    g_ps2xDebugToolTable = t;
    g_ps2xDebugToolsOn = true;
    g_ps2xIopDebugTools = true; // port 6404: the IOP's debug switches and log lines too
    std::fprintf(stderr, "[debug] tools loaded from %s\n", rel);
}

void ps2xDebugToolsStart(uint8_t *rdram, uint8_t *gsMemory, std::function<uint64_t()> vsync)
{
    g_rdram.store(rdram, std::memory_order_release);
    g_gsMemory.store(gsMemory, std::memory_order_release);
    g_vsync = std::move(vsync);
    if (g_ps2xDebugToolTable && g_ps2xDebugToolTable->onStart)
        g_ps2xDebugToolTable->onStart();
}

void ps2xDebugToolsFrame()
{
    const uint64_t f = g_frames.fetch_add(1u, std::memory_order_relaxed) + 1u;
    if (g_ps2xDebugToolTable && g_ps2xDebugToolTable->onFrame)
        g_ps2xDebugToolTable->onFrame(f);
}

void ps2xDebugToolsKey(int key)
{
    if (g_ps2xDebugToolTable && g_ps2xDebugToolTable->onKey)
        g_ps2xDebugToolTable->onKey(key);
}

void ps2xDebugToolsShutdown()
{
    static bool s_done = false;
    if (s_done || !g_ps2xDebugToolTable)
        return;
    s_done = true;
    if (g_ps2xDebugToolTable->onShutdown)
        g_ps2xDebugToolTable->onShutdown();
}

#endif // PS2X_DEBUG_TOOLS
