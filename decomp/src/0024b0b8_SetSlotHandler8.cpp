// 0x24B0B8 SetSlotHandler8(fn): +8 of the slot (block 0x730FC8) at the offset held at gp-0x7110 = fn, or the default
// 0x24A5F0 when fn is 0; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24B0B8, SetSlotHandler8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t off = g.ld32(gp - 0x7110);
    g.st32(off + 0x730FC8u + 8, reg64(ctx, 4) != 0 ? arg(ctx, 0) : 0x24A5F0u);
    ret(ctx, 1);
}
