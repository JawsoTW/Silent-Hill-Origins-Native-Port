// 0x28E9A8 ScaleBiasColors4(out, c1, c2, c3, c0, scale, bias): four RGBA float colours, each channel * scale +
// bias clamped to 0..255, to out+0 (c0), +0x18 (c3), +0x30 (c1) and +0x48 (c2); then the c0 result as 4 bytes at
// out+0x60 (truncated). Returns out; f0 = the alpha byte's integer bits, as the original leaves it.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x28E9A8, ScaleBiasColors4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), scale = arg(ctx, 5), bias = arg(ctx, 6);
    const uint32_t src[4] = {arg(ctx, 4), arg(ctx, 3), arg(ctx, 1), arg(ctx, 2)};
    float c0[4] = {};
    for (uint32_t k = 0; k < 4; ++k)
        for (uint32_t i = 0; i < 4; ++i)
        {
            const float v = max_s(min_s(add_s(mul_s(g.ldf(src[k] + i * 4), g.ldf(scale + i * 4)), g.ldf(bias + i * 4)),
                                    fbits(0x437F0000u)), 0.0f); // 255
            g.stf(out + k * 0x18 + i * 4, v);
            if (k == 0)
                c0[i] = v;
        }
    int32_t b = 0;
    for (uint32_t i = 0; i < 4; ++i)
    {
        b = cvtws(c0[i]);
        g.st8(out + 0x60 + i, static_cast<uint8_t>(b));
    }
    ctx->f[0] = std::bit_cast<float>(b);
    ret(ctx, out);
}
