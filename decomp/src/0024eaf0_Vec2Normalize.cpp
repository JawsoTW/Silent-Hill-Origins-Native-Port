// 0x24EAF0 Vec2Normalize(out, v): length = sqrt(x^2 + y^2); out = v / length (v * 1 / length; v * length when the
// length is not above 0). A length <= 0 reports error {1, 0x24A120(0x19)} with 0x24A068. Returns the length (f0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24EAF0, Vec2Normalize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1);
    const float yy = mul_s(g.ldf(v + 4), g.ldf(v + 4));
    const float sum = add_s(mul_s(g.ldf(v), g.ldf(v)), yy);
    const float length = sqrt_s(sum);
    float scale = length;
    if (lt_s(0.0f, length))
        scale = div_s(1.0f, length);
    g.stf(out, mul_s(g.ldf(v), scale));
    const float y = mul_s(g.ldf(v + 4), scale);
    g.stf(out + 4, y);
    ctx->f[1] = y;
    ctx->f[2] = scale;
    if (le_s(length, 0.0f))
    {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0x19}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    }
    ctx->f[0] = length;
    ctx->pc = reg(ctx, 31);
}
