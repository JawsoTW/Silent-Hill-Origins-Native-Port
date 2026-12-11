// port 5700: the RAM counter for the audio patches (5700-5703). These go in before port 5900 (build.bat applies ports
// by number), so they count into 5900's shared counter (ps2x_mem_5900.h) when it is there, and into nothing until then.
#pragma once
#if __has_include("ps2x_mem_5900.h")
#include "ps2x_mem_5900.h"
#else
#include <cstdint>
enum Ps2xMemCat5700
{
    PS2X_MEM_TEXTURES = 0,
    PS2X_MEM_GEOMETRY,
    PS2X_MEM_AUDIO,
    PS2X_MEM_DISC_IOP,
    PS2X_MEM_CACHES
};
inline void ps2xMemAdd5900(int, int64_t) {}
struct Ps2xMemTracked5900
{
    int cat;
    int64_t counted = 0;
    explicit Ps2xMemTracked5900(int c) : cat(c) {}
    void set(int64_t bytes) { counted = bytes < 0 ? 0 : bytes; }
    void add(int64_t bytes) { set(counted + bytes); }
};
#endif
