// 0x2BDDF8 PushStreamEntry(obj, value): adds value and three 0s to the arrays at obj+0xE8 / +0xC4 / +0xDC / +0xD0
// (counts at +0xEC, +0xC8, +0xE0); returns the last slot.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2BDDF8, PushStreamEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0xE8);
    const uint32_t t2 = g.ld32(obj + 0xC4);
    const uint32_t t3 = t1 + (g.ld32(obj + 0xEC) << 2);
    const uint32_t t4 = g.ld32(obj + 0xDC);
    g.st32(t3, value);
    const uint32_t t5 = g.ld32(obj + 0xD0);
    const uint32_t t6 = t2 + (g.ld32(obj + 0xC8) << 2);
    g.st32(t6, 0);
    const uint32_t t7 = t4 + (g.ld32(obj + 0xE0) << 2);
    g.st32(t7, 0);
    const uint32_t t8 = t5 + (g.ld32(obj + 0xE0) << 2);
    g.st32(t8, 0);
    ret(ctx, t8);
}
