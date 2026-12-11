// 0x2EDD08 SetFloat10Unless1(obj, other, f12): unless bit 0 of other+0 is set: the float obj+0x10 = f12 and flag 0x20
// set in obj+0, returns 1; else returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EDD08, SetFloat10Unless1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(arg(ctx, 1)) & 1)
        return ret(ctx, 0);
    const uint32_t flags = g.ld32(obj);
    g.stf(obj + 0x10, farg(ctx, 0));
    g.st32(obj, flags | 0x20);
    ret(ctx, 1);
}
