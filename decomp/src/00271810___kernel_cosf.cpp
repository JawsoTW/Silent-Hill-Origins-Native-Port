// 0x271810 __kernel_cosf(x, y) (newlib kf_cos.c, with the EE's float math): cos on [-pi/4, pi/4], x in f12, tail
// y in f13. Result in f0.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x271810, __kernel_cosf, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const float x = farg(ctx, 0), y = farg(ctx, 1), one = 1.0f, half = 0.5f;
    const uint32_t ix = std::bit_cast<uint32_t>(x) & 0x7FFFFFFFu;
    if (ix < 0x32000000u && cvtws(x) == 0) // |x| < 2^-27 and (int)x == 0
    {
        ctx->f[0] = one;
        return retVoid(ctx);
    }
    const float C1 = fbits(0x3D2AAAABu), C2 = fbits(0xBAB60B61u), C3 = fbits(0x37D00D01u),
                C4 = fbits(0xB493F27Cu), C5 = fbits(0x310F74F6u), C6 = fbits(0xAD47D74Eu);
    const float z = mul_s(x, x);
    float p = add_s(mul_s(z, C6), C5);
    p = add_s(mul_s(z, p), C4);
    p = add_s(mul_s(z, p), C3);
    p = add_s(mul_s(z, p), C2);
    p = add_s(mul_s(z, p), C1);
    const float r = mul_s(z, p);
    if (ix < 0x3E99999Au) // |x| < 0.3
    {
        ctx->f[0] = sub_s(one, sub_s(mul_s(z, half), sub_s(mul_s(z, r), mul_s(x, y))));
        return retVoid(ctx);
    }
    const float qx = fbits(ix > 0x3F480000u ? 0x3E900000u : ix - 0x01000000u); // 0.28125 above 0.78125, else x/4
    const float hz = sub_s(mul_s(z, half), qx), a = sub_s(one, qx);
    ctx->f[0] = sub_s(a, sub_s(hz, sub_s(mul_s(z, r), mul_s(x, y))));
    retVoid(ctx);
}
