// 0x255918 UnlinkEntry(value): takes the entry (index + the base at gp-0x7A44) out of its list and zeroes its 3
// words; returns a0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255918, UnlinkEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t value = arg(ctx, 1);
    const uint32_t t1 = value + g.ld32(gp - 0x7A44);
    const uint32_t t2 = g.ld32(t1 + 4);
    const uint32_t t3 = g.ld32(t1 + 8);
    g.st32(t3, t2);
    const uint32_t t4 = g.ld32(t1 + 4);
    const uint32_t t5 = g.ld32(t1 + 8);
    g.st32(t4 + 4, t5);
    g.st32(t1, 0);
    g.st32(t1 + 8, 0);
    g.st32(t1 + 4, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (argument 0, the whole register)
    retVoid(ctx);
}
