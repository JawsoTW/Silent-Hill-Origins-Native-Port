// 0x3223F0 RingStep3223F0 (q): q->+4 += 1 and the byte cursor q->+0xC moves on one, back to q + 0x10 when it reaches
// q + 0x10 + q->+0. Returns the new count, or q + 0x10 when it wrapped
#include "decomp_d.h"

PS2X_DECOMP(0x3223F0, RingStep3223F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0);
    const uint32_t count = g.ld32(q + 4) + 1, cur = g.ld32(q + 0xC) + 1;
    g.st32(q + 4, count);
    g.st32(q + 0xC, cur);
    if (cur != q + (g.ld32(q) + 0x10))
    {
        ret(ctx, count);
        return;
    }
    g.st32(q + 0xC, q + 0x10);
    ret(ctx, q + 0x10);
}
