// 0x247788 GetPairAt6B416C(base, outB, outA): the two words +8 / +0xC at base + the offset held at 0x6B416C go to
// *outA / *outB; returns base.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x247788, GetPairAt6B416C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = arg(ctx, 0), e = base + g.ld32(0x6B416Cu);
    g.st32(arg(ctx, 2), g.ld32(e + 8));
    g.st32(arg(ctx, 1), g.ld32(e + 0xC));
    setReg64(ctx, 2, reg64(ctx, 4)); // v0 = base
    retVoid(ctx);
}
