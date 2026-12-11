// 0x2AA858 ClipAgainstPlane (out, near, far, i, scale f12, dist f13): t = near[i] * scale - dist. t < 0: returns 1 (with out: out =
// {0, 1.0}). Else with out: out = {t, u = -far[i] * scale}; returns 1 when u >= t, -1 when u < t and u < 0, else
// 0. Without out: 1 when t < 0, else 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AA858, ClipAgainstPlane, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), i4 = arg(ctx, 3) << 2;
    const float scale = farg(ctx, 0), dist = farg(ctx, 1);
    const float zero = fbits(0);
    const float scaled = mul_s(g.ldf(i4 + arg(ctx, 1)), scale);
    const float t = sub_s(scaled, dist);
    const bool behind = lt_s(t, zero);
    if (reg64(ctx, 4) == 0)
    {
        ctx->f[0] = scaled;
        ret(ctx, behind ? 1u : 0u);
        return;
    }
    if (behind)
    {
        g.stf(out, zero);
        ctx->f[0] = fbits(0x3F800000u);
        g.stf(out + 4, ctx->f[0]);
        ret(ctx, 1);
        return;
    }
    g.stf(out, t);
    const float u = mul_s(neg_s(g.ldf(i4 + arg(ctx, 2))), scale);
    g.stf(out + 4, u);
    if (!lt_s(u, t))
    {
        ctx->f[0] = u;
        ret(ctx, 1);
        return;
    }
    ctx->f[0] = u;
    ret(ctx, lt_s(u, zero) ? 0xFFFFFFFFu : 0u);
}
