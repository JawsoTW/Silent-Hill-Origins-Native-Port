// 0x270748 Sqrtf270748(x) (newlib e_sqrtf / __ieee754_sqrtf): square root worked out bit by bit on the IEEE bits.
// Inf and NaN give x * x + x, +-0 itself, a negative number (x - x) / (x - x), a denormal is normalized first. The
// result is rounded to nearest by the last bit test, as fdlibm does it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
// Here that is for the special cases' x * x + x and (x - x) / (x - x).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x270748, Sqrtf270748, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const float x = farg(ctx, 0);
    int32_t ix = static_cast<int32_t>(asBits(x));
    if ((static_cast<uint32_t>(ix) & 0x7F800000u) == 0x7F800000u) // Inf or NaN
    {
        ctx->f[0] = add_s(mul_s(x, x), x);
        return ret(ctx, 0x7F800000u);
    }
    if (ix <= 0)
    {
        const uint32_t magnitude = static_cast<uint32_t>(ix) & 0x7FFFFFFFu;
        ctx->f[0] = x;
        if (magnitude != 0) // negative: NaN
        {
            const float zero = sub_s(x, x);
            ctx->f[0] = div_s(zero, zero);
        }
        return ret(ctx, magnitude);
    }
    int32_t m = ix >> 23;
    if (m == 0) // denormal
    {
        int32_t i = 0;
        do
        {
            ix <<= 1;
            ++i;
        } while ((ix & 0x800000) == 0);
        m = 1 - i;
    }
    m -= 127;
    ix = static_cast<int32_t>((static_cast<uint32_t>(ix) & 0x7FFFFFu) | 0x800000u);
    ix = static_cast<int32_t>(static_cast<uint32_t>(ix) << (m & 1)); // odd exponent: double the fraction
    m >>= 1;
    ix = static_cast<int32_t>(static_cast<uint32_t>(ix) << 1);
    int32_t q = 0, s = 0;
    for (uint32_t r = 0x1000000u; r != 0; r >>= 1)
    {
        const int32_t t = s + static_cast<int32_t>(r);
        if (!(ix < t))
        {
            s = t + static_cast<int32_t>(r);
            ix -= t;
            q += static_cast<int32_t>(r);
        }
        ix = static_cast<int32_t>(static_cast<uint32_t>(ix) << 1);
    }
    if (ix != 0)
        q += q & 1;
    const uint32_t bits = static_cast<uint32_t>((q >> 1) + 0x3F000000 + (m << 23));
    ctx->f[0] = asFloat(bits);
    return ret(ctx, bits);
}
