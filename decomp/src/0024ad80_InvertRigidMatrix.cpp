// 0x24AD80 InvertRigidMatrix(out, m): out = the inverse of a rotation + translation 4x4 matrix (rows 16 bytes):
// the 3x3 part transposed, translation = -(t . each column). Sets out+0xC to 3 (the flags word). Returns out; f0 =
// m[0x38] * m[0x28].
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24AD80, InvertRigidMatrix, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), m = arg(ctx, 1);
    for (uint32_t r = 0; r < 3; ++r)
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(out + r * 0x10 + c * 4, g.ldf(m + c * 0x10 + r * 4));
    float last = 0.0f;
    for (uint32_t c = 0; c < 3; ++c)
    {
        const float a = g.ldf(m + c * 0x10), b = g.ldf(m + c * 0x10 + 4), cc = g.ldf(m + c * 0x10 + 8);
        last = mul_s(g.ldf(m + 0x38), cc);
        g.stf(out + 0x30 + c * 4, neg_s(add_s(add_s(mul_s(g.ldf(m + 0x30), a), mul_s(g.ldf(m + 0x34), b)), last)));
    }
    g.st32(out + 0xC, 3);
    ctx->f[0] = last;
    ret(ctx, out);
}
