// 0x308DD8 modff (x f12, &ip): newlib's modff on the float's bits: *ip = the integer part, returns (f0) the fraction (x - *ip,
// with *ip read back), or a signed 0 when x is whole or too big for a fraction (exponent 23+); |x| < 1: *ip = a
// signed 0 and returns x. v0 is left as the game leaves it (0x80000000, or the inverted mask)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x308DD8, modff, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ip = arg(ctx, 0);
    const uint32_t bits = std::bit_cast<uint32_t>(farg(ctx, 0));
    const int32_t exponent = static_cast<int32_t>((bits >> 23) & 0xFFu) - 0x7F;
    const uint32_t sign = bits & 0x80000000u;
    if (exponent >= 23) // no fraction bits
    {
        g.st32(ip, bits);
        ctx->f[0] = std::bit_cast<float>(sign);
        ret(ctx, 0x80000000u);
        return;
    }
    if (exponent < 0) // |x| < 1
    {
        g.st32(ip, sign);
        ctx->f[0] = std::bit_cast<float>(bits);
        ret(ctx, 0x80000000u);
        return;
    }
    const uint32_t fractionMask = 0x007FFFFFu >> exponent;
    if ((bits & fractionMask) == 0) // already whole
    {
        g.st32(ip, bits);
        ctx->f[0] = std::bit_cast<float>(sign);
        ret(ctx, 0x80000000u);
        return;
    }
    g.st32(ip, bits & ~fractionMask);
    ctx->f[0] = sub_s(std::bit_cast<float>(bits), g.ldf(ip));
    ret(ctx, ~fractionMask);
}
