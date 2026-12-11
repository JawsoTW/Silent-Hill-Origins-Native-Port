// ps2x_iop_debug.h (sho-origins-native port 6404): the IOP side of the optional debug tools (debug\sho_debug.dll,
// core's ps2x_debug_tools.h). g_ps2xIopDebugTools (iop_spu2.cpp) is set by sho.exe when the DLL loaded; the
// IOP's debug switches (PS2X_IOP_TRACE, PS2X_SPU2_LOG, PS2X_MC_LOG, ...) and its verbose log lines check it.
// PS2X_DEBUG_TOOLS=0 (release build): constexpr off, compiled out.
#pragma once
#include <cstdlib>

#ifndef PS2X_DEBUG_TOOLS
#define PS2X_DEBUG_TOOLS 1
#endif

#if PS2X_DEBUG_TOOLS
extern bool g_ps2xIopDebugTools; // iop_spu2.cpp; set by core's ps2x_debug_host.cpp
inline bool ps2xIopDebugTools() { return g_ps2xIopDebugTools; }
inline const char *ps2xIopDebugEnv(const char *name) { return g_ps2xIopDebugTools && name ? std::getenv(name) : nullptr; }
#else
constexpr bool ps2xIopDebugTools() { return false; }
constexpr const char *ps2xIopDebugEnv(const char *) { return nullptr; }
#endif
