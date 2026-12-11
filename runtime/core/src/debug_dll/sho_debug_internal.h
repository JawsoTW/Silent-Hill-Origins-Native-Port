// sho_debug_internal.h (sho-origins-native port 6400): shared by the debug DLL's own files
#pragma once
#include "ps2x_debug_api.h"

namespace shodebug
{
    extern const Ps2xDebugHost *g_host;
    void log(const char *format, ...);   // one line to sho_run.log
    const char *env(const char *name);   // the exe's environment
    void installTools(Ps2xDebugTools &t); // sho_debug_tools.cpp: each tool fills in its entries
    void installCapture(Ps2xDebugTools &t); // port 6401 (sho_debug_capture.cpp)
    void installReplay(Ps2xDebugTools &t);  // port 6402 (sho_debug_replay.cpp)
    void replayShutdown();
    void installGod(Ps2xDebugTools &t);     // port 6403 (sho_debug_god.cpp)
}
