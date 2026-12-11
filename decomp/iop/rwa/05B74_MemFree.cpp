// rwa 0x5B74 MemFree(block): frees through g_freeHook (a tail call).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x5B74, MemFree)
{
    const uint32_t hook = ld32(c, mod(c, g_freeHook));
    c.v0 = hook; // jr v0
    ret(c, call(c, hook, arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
