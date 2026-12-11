// 0x308888 SetCallback(obj, fn, arg): sets obj->+0x14's +0x18 = fn and +0x1C = arg; with fn = 0 the default
// (0x5C0EC0, 0x20) instead. Returns obj, or 0 if obj or obj->+0x14 is 0, or fn is set but arg is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x308888, SetCallback, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), fn = arg(ctx, 1), a = arg(ctx, 2);
    if (obj == 0)
        return ret(ctx, 0);
    const uint32_t cb = g.ld32(obj + 0x14);
    if (cb == 0)
        return ret(ctx, 0);
    if (fn == 0)
    {
        g.st32(cb + 0x18, 0x5C0EC0u);
        g.st32(g.ld32(obj + 0x14) + 0x1C, 0x20);
        return ret(ctx, obj);
    }
    if (a == 0)
        return ret(ctx, 0);
    g.st32(cb + 0x18, fn);
    g.st32(g.ld32(obj + 0x14) + 0x1C, a);
    ret(ctx, obj);
}
