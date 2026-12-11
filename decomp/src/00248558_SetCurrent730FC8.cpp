// 0x248558 SetCurrent730FC8(p): p != 0: the word at 0x730FC8 + the offset at gp-0x6EE8 = p. p == 0: the current slot
// (0x730FC8 + the offset at 0x6B4188) goes back to its saved value (slot +0x20). Returns the current slot's value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x248558, SetCurrent730FC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const uint32_t off = g.ld32(reg(ctx, 28) - 0x6EE8u);
    if (p != 0)
        g.st32(0x730FC8u + off, p);
    else
    {
        const uint32_t slot = 0x730FC8u + g.ld32(0x6B4188u);
        g.st32(slot, g.ld32(slot + 0x20));
    }
    ret(ctx, g.ld32(0x730FC8u + g.ld32(0x6B4188u)));
}
