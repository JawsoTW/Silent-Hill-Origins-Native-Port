// 0x272CF8 Scalbnf272CF8(x, n) (newlib s_scalbnf): x * 2^n by moving the exponent bits. Zero gives itself, Inf /
// NaN x + x, a denormal is first scaled by 2^25 (and n below -50000 then gives 1e-30 * x), an exponent past the
// top gives copysignf(1e30, x) * 1e30 (0x272EA0), one below the bottom 1e-30 * copysignf(1e-30, x) (or the
// overflow answer when n is above 50000), a result that becomes denormal is built 25 up and scaled by 2^-25.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x272CF8, Scalbnf272CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const float savedF20 = ctx->f[20];
    g.stf(frame.at(0x10), savedF20);
    const int32_t n = static_cast<int32_t>(arg(ctx, 0));
    uint32_t ix = asBits(farg(ctx, 0));
    const float tiny = fbits(0x0DA24260u), huge = fbits(0x7149F2CAu);
    int32_t k = static_cast<int32_t>(ix & 0x7F800000u) >> 23;
    if (k == 0)
    {
        if ((ix & 0x7FFFFFFFu) == 0) // +-0
        {
            ctx->f[0] = asFloat(ix);
            return ret(ctx, 0);
        }
        const float scaled = mul_s(asFloat(ix), fbits(0x4C000000u)); // 2^25
        ctx->f[1] = scaled;
        ix = asBits(scaled);
        k = (static_cast<int32_t>(ix & 0x7F800000u) >> 23) - 25;
        if (n < -50000) // underflow
        {
            ctx->f[0] = mul_s(scaled, tiny);
            return ret(ctx, 1);
        }
    }
    if (k == 0xFF) // Inf or NaN
    {
        ctx->f[2] = asFloat(ix);
        ctx->f[0] = add_s(asFloat(ix), asFloat(ix));
        return ret(ctx, 0xFFu);
    }
    k += n;
    // copysignf(big or small, x) * the same
    auto saturate = [&](float magnitude, uint32_t v0)
    {
        ctx->f[20] = magnitude;
        ctx->f[12] = magnitude;
        ctx->f[13] = asFloat(ix);
        setReg(ctx, 2, v0);
        setReg(ctx, 5, ix);
        setReg(ctx, 6, ix);
        setReg(ctx, 3, static_cast<uint32_t>(k));
        call(rdram, ctx, runtime, 0x272EA0u, {});
        ctx->f[0] = mul_s(ctx->f[0], magnitude);
        const uint32_t v0After = reg(ctx, 2);
        ctx->f[20] = savedF20;
        return ret(ctx, v0After);
    };
    if (!(k < 0xFF))
        return saturate(huge, 0);
    const uint32_t kept = ix & 0x807FFFFFu;
    if (k > 0)
    {
        ctx->f[0] = asFloat(kept | (static_cast<uint32_t>(k) << 23));
        return ret(ctx, kept);
    }
    if (k < -24)
    {
        const bool over = 50000 < n; // n so big that k + n wrapped
        return saturate(over ? huge : tiny, over ? 1u : 0u);
    }
    ctx->f[1] = asFloat(kept | (static_cast<uint32_t>(k + 25) << 23));
    ctx->f[0] = mul_s(ctx->f[1], fbits(0x33000000u)); // 2^-25
    return ret(ctx, kept);
}
