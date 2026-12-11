// rwa 0x9BF0 CallbackCall(const Callback *cb { arg0, fn, arg1 }): a tail call of cb->fn(cb->arg0, cb->arg1) (a2, a3
// pass through).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9BF0, CallbackCall)
{
    const uint32_t cb = arg(c, 0);
    c.v0 = ld32(c, cb + 4); // jr v0
    call(c, ld32(c, cb + 4), ld32(c, cb), ld32(c, cb + 8), c.a[2], c.a[3]);
}
