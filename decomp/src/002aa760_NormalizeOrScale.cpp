// 0x2AA760 NormalizeOrScale (out, v, fallback, f12): when |v|^2 is above the epsilon at gp-0x7F40, out = v / |v| and returns |v|; else out =
// fallback * f12 normalized (0x2B4830(out, out)), or with f12 = 0 out = 0x2B48B8's default normalized; returns 0 then
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AA760, NormalizeOrScale, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t out64 = reg64(ctx, 4), v64 = reg64(ctx, 5);
    const uint32_t out = static_cast<uint32_t>(out64), v = static_cast<uint32_t>(v64), fallback = arg(ctx, 2);
    const float eps = g.ldf(0x6BB070u - 0x7F40u);
    const float x = g.ldf(v);
    const float len2 = add_s(add_s(mul_s(x, x), mul_s(g.ldf(v + 4), g.ldf(v + 4))), mul_s(g.ldf(v + 8), g.ldf(v + 8)));
    if (lt_s(eps, len2))
    {
        const float inv = rsqrt_s(1.0f, len2);
        g.stf(out, mul_s(x, inv));
        g.stf(out + 4, mul_s(g.ldf(v + 4), inv));
        g.stf(out + 8, mul_s(g.ldf(v + 8), inv));
        ctx->f[0] = mul_s(inv, len2);
        setReg64(ctx, 2, v64);
        retVoid(ctx);
        return;
    }
    const float scale = farg(ctx, 0);
    setReg(ctx, 5, fallback);
    if (eq_s(scale, 0.0f))
    {
        setReg64(ctx, 4, out64);
        jal(rdram, ctx, runtime, 0x2B48B8u);
    }
    else
    {
        g.stf(out, mul_s(g.ldf(fallback), scale));
        g.stf(out + 4, mul_s(g.ldf(fallback + 4), scale));
        g.stf(out + 8, mul_s(g.ldf(fallback + 8), scale));
    }
    setReg64(ctx, 4, out64);
    setReg64(ctx, 5, out64);
    jal(rdram, ctx, runtime, 0x2B4830u);
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
