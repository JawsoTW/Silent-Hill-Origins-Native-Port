// 0x2F9960 SetEntry2F9960 (obj, i, x, y): entry i (12 bytes) of the table at obj->+0x40: +0xC = x (its old value returned),
// +0x10 = y, +0x14 = gp
#include "decomp_d.h"

PS2X_DECOMP(0x2F9960, SetEntry2F9960, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = g.ld32(arg(ctx, 0) + 0x40), off = arg(ctx, 1) * 0xCu;
    const uint32_t old = g.ld32(t + 0xC + off);
    g.st32(t + 0xC + off, arg(ctx, 2));
    g.st32(t + off + 0x10, arg(ctx, 3));
    g.st32(t + off + 0x14, reg(ctx, 28));
    ret(ctx, old);
}
