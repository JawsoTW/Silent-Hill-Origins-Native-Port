// sho_debug.cpp (sho-origins-native port 6400): debug\sho_debug.dll, the game's optional debug and test tools
// (ps2x_debug_api.h). sho.exe runs the same without it; delete the debug folder for a release (or build with
// build.bat DEBUG_TOOLS=0, which leaves the tools out of sho.exe as well).
// Everything here goes through the host table sho.exe hands over: nothing is imported from sho.exe.
#include "ps2x_debug_api.h"
#include "sho_debug_internal.h"

#include <cstdarg>
#include <cstddef>
#include <cstdio>

// port 12800: the in-game debugger (sho_dbg_12800.c, plain C)
extern "C" void shoDbgInstall12800(const Ps2xDebugHost *host);
extern "C" void shoDbgStart12800(void);
extern "C" void shoDbgOverlay12800(void);
extern "C" void shoDbgGuestCall12800(uint32_t target, uint32_t source, const uint32_t args[8], float f12);
extern "C" void shoDbgShutdown12800(void);

namespace shodebug
{
    const Ps2xDebugHost *g_host = nullptr;

    void log(const char *format, ...)
    {
        if (!g_host || !g_host->log)
            return;
        char line[2048];
        va_list a;
        va_start(a, format);
        std::vsnprintf(line, sizeof line, format, a);
        va_end(a);
        g_host->log(line);
    }

    const char *env(const char *name)
    {
        return g_host && g_host->getenv ? g_host->getenv(name) : nullptr;
    }
}

namespace
{
    Ps2xDebugTools g_tools{};

    void onStart() { shoDbgStart12800(); } // port 12800
    void onFrame(uint64_t) {}
    void onKey(int) {}
    void onShutdown()
    {
        shoDbgShutdown12800();      // port 12800: a paused game let go
        shodebug::replayShutdown(); // port 6402: the replay's sound file and saves
    }
}

extern "C"
#if defined(_WIN32)
__declspec(dllexport)
#else
__attribute__((visibility("default")))
#endif
const Ps2xDebugTools *ShoDebugInit(const Ps2xDebugHost *host)
{
    if (!host || host->version != PS2X_DEBUG_API_VERSION || host->size < sizeof(Ps2xDebugHost))
    {
        if (host && host->log)
            host->log("[debug] sho_debug.dll: sho.exe's debug interface is another version: no tools");
        return nullptr;
    }
    shodebug::g_host = host;
    g_tools.version = PS2X_DEBUG_API_VERSION;
    g_tools.size = sizeof(Ps2xDebugTools);
    g_tools.name = "sho_debug " __DATE__;
    g_tools.onStart = onStart;
    g_tools.onFrame = onFrame;
    g_tools.onKey = onKey;
    g_tools.onShutdown = onShutdown;
    shodebug::installTools(g_tools);
    // port 12800: the in-game debugger (F1), when this sho.exe offers its part of the host table
    if (host->size >= offsetof(Ps2xDebugHost, spotSave) + sizeof(host->spotSave))
    {
        shoDbgInstall12800(host);
        g_tools.onOverlay = shoDbgOverlay12800;
        g_tools.onGuestCall = shoDbgGuestCall12800;
    }
    return &g_tools;
}
