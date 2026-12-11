// 0x2E0EC0 FastLength (out, v): out = |v| by a table: len2 = x*x + y*y + z*z is stored at out; unless it is 0, its exponent is
// halved and the top 8 mantissa bits (plus the exponent's low bit) index the 16-bit table at 0x684400, which gives
// the result's mantissa bits. v0 = the result's bits (left as it was for 0), f0 = 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2E0EC0, FastLength, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1);
    const float x = g.ldf(v), y = g.ldf(v + 4), z = g.ldf(v + 8);
    const float len2 = add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z));
    g.stf(out, len2);
    ctx->f[0] = fbits(0);
    if (eq_s(len2, fbits(0)))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t bits = g.ld32(out);
    const uint32_t exponent = (bits >> 23) - 0x7F;
    g.st32(out, bits & 0x7FFFFFu);
    if ((exponent & 1u) != 0)
        g.st32(out, (bits & 0x7FFFFFu) | 0x800000u);
    const uint32_t index = g.ld16(out + 2);
    const uint32_t halfExp = static_cast<uint32_t>((static_cast<int32_t>(exponent << 16) >> 17) + 0x7F) << 23;
    const uint32_t mantissa = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16((index << 1) + 0x684400u)))) << 16;
    const uint32_t result = mantissa | halfExp;
    g.st32(out, result);
    ret(ctx, result);
}
