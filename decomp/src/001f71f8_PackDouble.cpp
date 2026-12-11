// 0x1F71F8 PackDouble(n): libgcc's soft-float __pack_d: the double (in v0, 64-bit) for n = {class +0, sign +4,
// exponent +8, fraction +0x10}, rounding the fraction to nearest even. As in UnpackDouble's build, tiny numbers are
// shifted down without rounding.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F71F8, PackDouble, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 0);
    const uint32_t cls = g.ld32(n), sign = g.ld32(n + 4);
    uint64_t frac = g.ld64(n + 0x10);
    uint32_t exp = 0;
    if (cls < 2) // NaN: quiet
    {
        frac |= 1ull << 51;
        exp = 0x7FF;
    }
    else if (cls == 4) // infinity
    {
        exp = 0x7FF;
        frac = 0;
    }
    else if (cls == 2 || frac == 0)
        frac = 0;
    else
    {
        const int32_t e = static_cast<int32_t>(g.ld32(n + 8));
        if (e < -0x3FE) // too small for a normal number
        {
            const int32_t shift = -0x3FE - e;
            frac = shift < 0x39 ? (frac >> (shift & 63)) >> 8 : 0;
        }
        else if (e >= 0x400) // too big: infinity
        {
            exp = 0x7FF;
            frac = 0;
        }
        else
        {
            exp = static_cast<uint32_t>(e) + 0x3FFu;
            if ((frac & 0xFF) != 0x80)
                frac += 0x7F;
            else if (frac & 0x100)
                frac += 0x80;
            if (frac > 0x1FFFFFFFFFFFFFFFull) // carried into the next bit
            {
                frac >>= 1;
                ++exp;
            }
            frac >>= 8;
        }
    }
    const uint64_t d = (static_cast<uint64_t>(sign & 1u) << 63) | (static_cast<uint64_t>(exp & 0x7FFu) << 52) |
                       (frac & 0xFFFFFFFFFFFFFull);
    setReg64(ctx, 2, d);
    retVoid(ctx);
}
