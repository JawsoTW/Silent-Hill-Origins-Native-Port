// 0x2D44B0 GetEffectSwingTerms (fx, a, b): 0x2D2EA0(fx, &v) (a vec4 in a 0x50-byte frame); b = v.xyz; with w = v.w and K at gp-0x7D6C:
// a = {w*w*K, the same, the same, 0, 0, 0, 1}; returns 2 * fx->+0x4C * w * w
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2D44B0, GetEffectSwingTerms, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    Frame frame(ctx, 0x50);
    const uint32_t v = frame.at(0);
    setReg(ctx, 5, v);
    jal(rdram, ctx, runtime, 0x2D2EA0u);
    const float w = g.ldf(v + 0xC);
    const float k = g.ldf(0x6BB070u - 0x7D6Cu);
    const uint64_t xy = g.ldu64(v);
    const uint32_t z = g.ld32(v + 8);
    g.stu64(b, xy);
    g.st32(b + 8, z);
    const float x = mul_s(w, mul_s(w, k));
    g.st32(a + 0xC, 0);
    g.st32(a + 0x10, 0);
    g.stf(a + 0x18, 1.0f);
    g.st32(a + 0x14, 0);
    g.stf(a + 0, x);
    g.stf(a + 8, x);
    g.stf(a + 4, x);
    const float r = g.ldf(fx + 0x4C);
    ctx->f[0] = mul_s(mul_s(add_s(r, r), w), w);
    setReg64(ctx, 2, xy);
    retVoid(ctx);
}
