// 0x24B108 TripleProduct(m): m = three vectors a (+0), b (+0x10), c (+0x20): returns a . (b x c) in f0 (the cross
// product's local copy on the stack isn't kept; v0 = m + 0x10, as the code leaves it).
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24B108, TripleProduct, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const float by = g.ldf(m + 0x14), bz = g.ldf(m + 0x18), cy = g.ldf(m + 0x24), cz = g.ldf(m + 0x28);
    const float bx = g.ldf(m + 0x10), cx = g.ldf(m + 0x20);
    const float x = sub_s(mul_s(by, cz), mul_s(bz, cy));
    const float z = sub_s(mul_s(bx, cy), mul_s(by, cx));
    const float y = sub_s(mul_s(bz, cx), mul_s(bx, cz));
    const float ax = g.ldf(m), ay = g.ldf(m + 4), az = g.ldf(m + 8);
    ctx->f[0] = add_s(add_s(mul_s(x, ax), mul_s(y, ay)), mul_s(z, az));
    ret(ctx, m + 0x10);
}
