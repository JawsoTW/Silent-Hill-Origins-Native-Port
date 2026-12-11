// 0x293348 MatrixToQuat293348(quat, matrix) (3x3 rotation, rows 16 bytes apart): 0 when either pointer is NULL.
// With a positive trace: s = sqrt(trace + 1), w = s / 2 (+0xC) and x / y / z = (m12 - m21, m20 - m02, m01 - m10) *
// (0.5 / s). Otherwise the largest diagonal element picks one of three helpers (0x2935A8 for m00, 0x293628 for
// m11, 0x2936A8 for m22), called with the same arguments. Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x293348, MatrixToQuat293348, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame
    const uint32_t q = arg(ctx, 0), m = arg(ctx, 1);
    if (q == 0 || m == 0)
        return ret(ctx, 0);
    const float m00 = g.ldf(m), m11 = g.ldf(m + 0x14u), m22 = g.ldf(m + 0x28u);
    ctx->f[4] = m00;
    ctx->f[2] = m11;
    ctx->f[3] = m22;
    ctx->f[0] = add_s(m00, m11);
    ctx->f[1] = 0.0f;
    const float trace = add_s(ctx->f[0], m22);
    ctx->f[5] = trace;
    if (lt_s(0.0f, trace))
    {
        const float s = sqrt_s(add_s(trace, fbits(0x3F800000u)));
        const float half = fbits(0x3F000000u);
        const float k = div_s(half, s);
        g.stf(q + 0xCu, mul_s(s, half));
        g.stf(q + 0u, mul_s(sub_s(g.ldf(m + 0x18u), g.ldf(m + 0x24u)), k));
        ctx->f[1] = mul_s(sub_s(g.ldf(m + 0x20u), g.ldf(m + 0x8u)), k);
        g.stf(q + 4u, ctx->f[1]);
        ctx->f[2] = g.ldf(m + 0x10u);
        ctx->f[0] = mul_s(sub_s(g.ldf(m + 4u), ctx->f[2]), k);
        g.stf(q + 8u, ctx->f[0]);
        ctx->f[3] = k;
        return ret(ctx, 1);
    }
    uint32_t helper;
    if (lt_s(m11, m00))
        helper = lt_s(m22, m00) ? 0x2935A8u : 0x2936A8u;
    else
        helper = lt_s(m22, m11) ? 0x293628u : 0x2936A8u;
    setReg(ctx, 2, helper);
    call(rdram, ctx, runtime, helper, {});
    return ret(ctx, 1);
}
