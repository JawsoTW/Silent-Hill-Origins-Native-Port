// 0x2BDE50 AdvanceStream(obj): rounds obj+0x100 up to 4, adds the current entry's size to +0xF4 and one to each
// count; returns the new +0xD4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2BDE50, AdvanceStream, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0xFC);
    const uint32_t t2 = g.ld32(obj + 0xE8);
    const uint32_t t3 = (g.ld32(obj + 0x100) + 3) & 0xFFFFFFFCu;
    g.st32(obj + 0x100, t3);
    const uint32_t t4 = g.ld32(obj + 0xF4) + g.ld32(t2 + (t1 << 2));
    const uint32_t t5 = g.ld32(obj + 0xEC) + 1;
    const uint32_t t6 = g.ld32(obj + 0xD4);
    const uint32_t t7 = g.ld32(obj + 0xC8) + 1;
    const uint32_t t8 = g.ld32(obj + 0xE0) + 1;
    g.st32(obj + 0xFC, t1 + 1);
    g.st32(obj + 0xF4, t4);
    g.st32(obj + 0xEC, t5);
    g.st32(obj + 0xC8, t7);
    g.st32(obj + 0xE0, t8);
    g.st32(obj + 0xD4, t6 + 1);
    ret(ctx, t6 + 1);
}
