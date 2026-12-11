// 0x25E8F8 GetAtGpOffset(off): the word at off + the base held at gp-0x79FC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E8F8, GetAtGpOffset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = g.ld32(reg(ctx, 28) - 0x79FCu);
    ret(ctx, g.ld32(arg(ctx, 0) + base));
}
