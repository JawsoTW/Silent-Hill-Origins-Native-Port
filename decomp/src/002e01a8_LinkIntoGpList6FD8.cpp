// 0x2E01A8 LinkIntoGpList6FD8(obj): puts obj (links at +0x40/+0x44) at the front of the list at gp-0x6FD8 and clears
// bit 0 of obj+0x4C; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E01A8, LinkIntoGpList6FD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x40, 0);
    const uint32_t t1 = g.ld32(gp - 0x6FD8);
    g.st32(obj + 0x40, t1);
    g.st32(obj + 0x44, gp - 0x6FD8);
    const uint32_t t2 = g.ld32(gp - 0x6FD8);
    g.st32(t2 + 4, obj + 0x40);
    g.st32(gp - 0x6FD8, obj + 0x40);
    const uint32_t t3 = g.ld32(obj + 0x4C) & 0xFFFFFFFEu;
    g.st32(obj + 0x4C, t3);
    ret(ctx, 1);
}
