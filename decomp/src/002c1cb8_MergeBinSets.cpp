// 0x2C1CB8 MergeBinSets(a, b): merges the one of a / b at the higher address into the lower one (see AssignToBins):
// the totals at +0x30..+0x44 are added, the source's node list (+0x28) is linked after the last bin's first node of
// the target (bins at +8, last bin number +0x2C), that bin then gets the source's last bin's node, and the source's
// +4 points at the target. Returns the target.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C1CB8, MergeBinSets, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t a2C = g.ld32(a + 0x2C), b2C = g.ld32(b + 0x2C);
    const bool aFirst = a < b;
    const uint32_t d = aFirst ? a : b, s = aFirst ? b : a;
    const uint32_t dBin = aFirst ? a2C : b2C, sBin = aFirst ? b2C : a2C;
    // (the original's exact order of loads and stores, so overlapping objects come out the same)
    const uint32_t s3C = g.ld32(s + 0x3C), d3C = g.ld32(d + 0x3C), d40 = g.ld32(d + 0x40), d38 = g.ld32(d + 0x38);
    g.st32(d + 0x3C, d3C + s3C);
    const uint32_t dLast = d + 8 + dBin * 8, sLast = s + sBin * 8 + 8;
    const uint32_t last = g.ld32(dLast), s40 = g.ld32(s + 0x40), s28 = g.ld32(s + 0x28), d44 = g.ld32(d + 0x44);
    g.st32(d + 0x40, d40 + s40);
    g.st32(last, s28);
    const uint32_t s38 = g.ld32(s + 0x38), head = g.ld32(s + 0x28), last2 = g.ld32(dLast);
    g.st32(d + 0x38, d38 + s38);
    g.st32(head + 4, last2);
    const uint32_t s44 = g.ld32(s + 0x44), d30 = g.ld32(d + 0x30), sl = g.ld32(sLast);
    g.st32(d + 0x44, d44 + s44);
    g.st32(dLast, sl);
    const uint32_t s30 = g.ld32(s + 0x30), d34 = g.ld32(d + 0x34);
    g.st32(s + 4, d);
    g.st32(d + 0x30, d30 + s30);
    g.st32(d + 0x34, d34 + g.ld32(s + 0x34));
    setReg64(ctx, 2, reg64(ctx, aFirst ? 4 : 5));
    retVoid(ctx);
}
