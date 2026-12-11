// port 5800: the RAM counter for the disc + IOP patches (5800-5806). These go in before port 5900 (build.bat applies
// ports by number), so they count into 5900's shared counter (ps2x_mem_5900.h) when it is there, and into nothing
// until then (port 5700's stand-ins, plus the one 5700 doesn't have).
#pragma once
#if __has_include("ps2x_mem_5900.h")
#include "ps2x_mem_5900.h"
#else
#include "ps2x_mem_5700.h"
inline void ps2xMemSub5900(int, int64_t) {}
#endif
