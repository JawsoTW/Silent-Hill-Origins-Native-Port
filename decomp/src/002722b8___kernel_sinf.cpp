// 0x2722B8 __kernel_sinf(x, y, iy) (newlib kf_sin.c, with the EE's float math): sin on [-pi/4, pi/4], x in f12,
// tail y in f13, iy in a0 (0 = y is 0). Result in f0.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2722B8, __kernel_sinf, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const float x = farg(ctx, 0), y = farg(ctx, 1);
    const uint32_t ix = std::bit_cast<uint32_t>(x) & 0x7FFFFFFFu;
    if (ix < 0x32000000u && cvtws(x) == 0) // |x| < 2^-27 and (int)x == 0
    {
        ctx->f[0] = x;
        return retVoid(ctx);
    }
    const float S1 = fbits(0xBE2AAAABu), S2 = fbits(0x3C088889u), S3 = fbits(0xB9500D01u),
                S4 = fbits(0x3638EF1Bu), S5 = fbits(0xB2D72F34u), S6 = fbits(0x2F2EC9D3u);
    const float z = mul_s(x, x);
    const float v = mul_s(z, x);
    const float r = add_s(mul_s(z, add_s(mul_s(z, add_s(mul_s(z, add_s(mul_s(z, S6), S5)), S4)), S3)), S2);
    if (reg64(ctx, 4) == 0)
        ctx->f[0] = add_s(x, mul_s(v, add_s(mul_s(z, r), S1)));
    else
        ctx->f[0] = sub_s(x, sub_s(sub_s(mul_s(z, sub_s(mul_s(y, fbits(0x3F000000u)), mul_s(v, r))), y), mul_s(v, S1)));
    retVoid(ctx);
}
