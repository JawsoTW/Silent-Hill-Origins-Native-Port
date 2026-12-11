// 0x1911B0 SetTarget1B88(a, obj, clear): p = 0x1D8030(the arguments as they came)->+0x14; no p: returns 0;
// p->+0x1B88 = obj->+0x58 when clear is 0, obj is set (both all 64 bits), obj->+0x50 == 5 and obj->+0x54 == 14,
// else 0; returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1911B0, SetTarget1B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 5), clear = reg64(ctx, 6);
    const uint32_t r = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t p = g.ld32(r + 0x14);
    if (p == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (clear == 0 && objWhole != 0 && g.ld32(obj + 0x50) == 5 && g.ld32(obj + 0x54) == 14)
        g.st32(p + 0x1B88, g.ld32(obj + 0x58));
    else
        g.st32(p + 0x1B88, 0);
    ret(ctx, 1);
}
