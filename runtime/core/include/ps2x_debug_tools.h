// ps2x_debug_tools.h (sho-origins-native port 6400): sho.exe's side of the optional debug tools DLL
// (debug\sho_debug.dll, ps2x_debug_api.h). Included only by the runtime's own .cpp files, never by the game code's
// headers (so adding it recompiles nothing of the game).
//
//   ps2xDebugTools()   true when the DLL loaded: every debug key, report, probe, trace and verbose log line checks
//                      it (a plain global bool, so nothing slows the game)
//   ps2xDebugEnv(n)    getenv for the debug / test switches (PS2X_*_TRACE, _LOG, _PROBE, ...): NULL without the DLL,
//                      so those switches do nothing in a game without it
//   ps2xDebugTable()   the DLL's table (NULL without it)
//
// PS2X_DEBUG_TOOLS=0 (cmake -DPS2X_DEBUG_TOOLS=OFF, build.bat DEBUG_TOOLS=0, the release build): ps2xDebugTools() is
// constexpr false and ps2xDebugEnv() constexpr NULL, so every gated block is compiled out and there is no loader.
#pragma once

#include "ps2x_debug_api.h"

#include <cstdint>
#include <cstdio>
#include <functional>

// port 6405: where the repeated diagnostic report lines go (the [perf] / [ui2d] / [mem] / [hdfont] ... summaries every
// few seconds): stderr (sho_run.log) with the debug tools, else the null device, so a player's log keeps only the
// start-up, error and one-time lines
std::FILE *ps2xDiagLog();

#ifndef PS2X_DEBUG_TOOLS
#define PS2X_DEBUG_TOOLS 1
#endif

#if PS2X_DEBUG_TOOLS
extern bool g_ps2xDebugToolsOn;                        // ps2x_debug_host.cpp
extern const Ps2xDebugTools *g_ps2xDebugToolTable;     // ps2x_debug_host.cpp
inline bool ps2xDebugTools() { return g_ps2xDebugToolsOn; }
inline const Ps2xDebugTools *ps2xDebugTable() { return g_ps2xDebugToolTable; }
const char *ps2xDebugEnv(const char *name);            // getenv, only with the tools
void ps2xDebugToolsLoad();                             // once, early at start (main.cpp)
void ps2xDebugToolsStart(uint8_t *rdram, uint8_t *gsMemory, std::function<uint64_t()> vsync); // the game is about to run
void ps2xDebugToolsFrame();                            // each window frame (the run loop)
void ps2xDebugToolsKey(int key);                       // a debug key went down
void ps2xDebugToolsOverlay();                          // port 12800: the debugger's turn, before the frame is shown
void ps2xDebugToolsGuestCall(uint32_t target, uint32_t source, const uint32_t args[8], float f12); // port 12800
void ps2xDebugToolsShutdown();                         // the game closes (main.cpp)
#else
constexpr bool ps2xDebugTools() { return false; }
constexpr const Ps2xDebugTools *ps2xDebugTable() { return nullptr; }
constexpr const char *ps2xDebugEnv(const char *) { return nullptr; }
inline void ps2xDebugToolsLoad() {}
inline void ps2xDebugToolsStart(uint8_t *, uint8_t *, std::function<uint64_t()>) {}
inline void ps2xDebugToolsFrame() {}
inline void ps2xDebugToolsKey(int) {}
inline void ps2xDebugToolsOverlay() {}
inline void ps2xDebugToolsGuestCall(uint32_t, uint32_t, const uint32_t *, float) {}
inline void ps2xDebugToolsShutdown() {}
#endif
