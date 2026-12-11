// 0x24B2C8 MatrixIdentityError(m): how far a matrix is from identity: the sum of the squared differences of its
// right / up / at rows from the unit axes plus the squared position (f0), in the game's exact order of operations.
// v0 is left as m + 0x30.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24B2C8, MatrixIdentityError, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const float one = 1.0f;
    auto sq = [](float v) { return mul_s(v, v); };
    float f9 = sq(sub_s(g.ldf(m + 0x00), one));
    const float f4 = sq(sub_s(g.ldf(m + 0x14), one));
    const float f0a = sq(g.ldf(m + 0x04));
    const float f6a = sq(g.ldf(m + 0x10));
    const float f10a = sub_s(g.ldf(m + 0x28), one);
    f9 = add_s(f9, f0a);
    const float f5a = sq(g.ldf(m + 0x08));
    const float f2a = sq(g.ldf(m + 0x20));
    const float f7 = sq(g.ldf(m + 0x24));
    const float f6 = add_s(f6a, f4);
    const float f8 = sq(g.ldf(m + 0x18));
    f9 = add_s(f9, f5a);
    const float f0b = sq(f10a);
    const float f2 = add_s(f2a, f7);
    const float f5 = add_s(f6, f8);
    const float f1a = sq(g.ldf(m + 0x30));
    const float f3 = sq(g.ldf(m + 0x34));
    const float f10 = add_s(f2, f0b);
    float f0 = add_s(f9, f5);
    float f1 = add_s(f1a, f3);
    const float f4b = sq(g.ldf(m + 0x38));
    f0 = add_s(f0, f10);
    f1 = add_s(f1, f4b);
    f0 = add_s(f0, f1);
    ctx->f[0] = f0;
    ctx->f[1] = f1;
    ctx->f[2] = f2;
    ctx->f[3] = f3;
    ctx->f[4] = f4b;
    ctx->f[5] = f5;
    ctx->f[6] = f6;
    ctx->f[7] = f7;
    ctx->f[8] = f8;
    ctx->f[9] = f9;
    ctx->f[10] = f10;
    setReg(ctx, 3, m + 0x20);
    ret(ctx, m + 0x30);
}
