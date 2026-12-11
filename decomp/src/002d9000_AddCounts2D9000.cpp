// 0x2D9000 AddCounts2D9000 (obj, a, b): obj->+4 += 1, +8 += a, +0x10 += b, +0x14 += b * 11, +0x18 and +0x1C += b * 10, +0x20 +=
// b * 25; the word at 0x684090 = b; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2D9000, AddCounts2D9000, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const uint32_t c4 = g.ld32(obj + 4) + 1, c8 = g.ld32(obj + 8) + a, c10 = g.ld32(obj + 0x10) + b,
                   c14 = g.ld32(obj + 0x14) + b * 11, c18 = g.ld32(obj + 0x18) + b * 10,
                   c1c = g.ld32(obj + 0x1C) + b * 10, c20 = g.ld32(obj + 0x20) + b * 25;
    g.st32(obj + 4, c4);
    g.st32(obj + 8, c8);
    g.st32(obj + 0x10, c10);
    g.st32(obj + 0x14, c14);
    g.st32(obj + 0x18, c18);
    g.st32(obj + 0x1C, c1c);
    g.st32(obj + 0x20, c20);
    g.st32(0x684090u, b);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
