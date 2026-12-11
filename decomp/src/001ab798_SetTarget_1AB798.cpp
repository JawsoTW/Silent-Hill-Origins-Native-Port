// 0x1AB798 SetTarget_1AB798(self, unused, point): copies the 12-byte point to self +0x10 and sets self +0x24 to 1. Leaves the
// point's third word in a1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB798, SetTarget_1AB798, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), point = arg(ctx, 2);
    const uint64_t xy = g.ldu64(point);
    setReg64(ctx, 3, xy);
    setReg(ctx, 5, g.ld32(point + 8u));
    g.stu64(self + 0x10u, xy);
    g.st32(self + 0x18u, g.ld32(point + 8u));
    g.st32(self + 0x24u, 1u);
    ret(ctx, 1u);
}
