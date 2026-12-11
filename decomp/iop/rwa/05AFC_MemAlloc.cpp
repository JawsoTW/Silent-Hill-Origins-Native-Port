// rwa 0x5AFC MemAlloc(size, hint): allocates through g_allocHook (a tail call: whatever the hook returns).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x5AFC, MemAlloc)
{
    const uint32_t hook = ld32(c, mod(c, g_allocHook));
    c.v0 = hook; // jr v0
    ret(c, call(c, hook, arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
