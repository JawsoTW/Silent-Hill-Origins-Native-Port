// rwa 0xEEFC int IrqDispatch(uint32_t cores, IrqInfo *info): calls each fired core's handler from info (core 0:
// fn +0, arg +4; core 1: fn +8, arg +0xC) as fn(core, arg). Returns 1.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xEEFC, IrqDispatch)
{
    const uint32_t cores = arg(c, 0), info = arg(c, 1);
    frame(c, 0x20);
    for (uint32_t core = 0; core < 2; ++core)
        if (cores & (1u << core))
        {
            c.v0 = ld32(c, info + core * 8); // jalr v0
            call(c, c.v0, core, ld32(c, info + core * 8 + 4), arg(c, 2), arg(c, 3));
        }
    ret(c, 1);
}
