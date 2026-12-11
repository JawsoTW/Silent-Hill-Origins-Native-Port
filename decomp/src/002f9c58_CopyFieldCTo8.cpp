// 0x2F9C58 CopyFieldCTo8(obj): obj+8 = obj+0xC; returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F9C58, CopyFieldCTo8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0xC);
    g.st32(obj + 8, t1);
    ret(ctx, t1);
}
