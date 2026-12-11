// 0x1F7AD8 CompareParts(a, b): libgcc's software-float __fpcmp_parts: compares two unpacked numbers {+0 class,
// +4 sign, +8 exponent, +0x10 fraction (64 bits)}. Either NaN (class 0/1): 1. Infinities (4) and zeros (2) by sign;
// two numbers by sign, then exponent (signed), then fraction (unsigned): -1, 0 or 1 (flipped for negatives).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F7AD8, CompareParts, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const auto bySign = [&](uint32_t sign, int32_t ifPositive) { return sign == 0 ? ifPositive : -ifPositive; };

    const uint32_t ka = g.ld32(a);
    if (ka < 2)
        return ret(ctx, 1);
    const uint32_t kb = g.ld32(b);
    if (kb < 2)
        return ret(ctx, 1);
    int32_t result;
    if (ka == 4)
        result = kb != 4 ? bySign(g.ld32(a + 4u), 1)
                         : static_cast<int32_t>(g.ld32(b + 4u) - g.ld32(a + 4u));
    else if (kb == 4)
        result = bySign(g.ld32(b + 4u), -1);
    else if (ka == 2)
        result = kb == 2 ? 0 : bySign(g.ld32(b + 4u), -1);
    else if (kb == 2)
        result = bySign(g.ld32(a + 4u), 1);
    else
    {
        const uint32_t sign = g.ld32(a + 4u);
        if (sign != g.ld32(b + 4u))
            result = bySign(sign, 1);
        else
        {
            const int32_t ea = static_cast<int32_t>(g.ld32(a + 8u)), eb = static_cast<int32_t>(g.ld32(b + 8u));
            if (eb < ea)
                result = bySign(sign, 1);
            else if (ea < eb)
                result = bySign(sign, -1);
            else
            {
                const uint64_t fa = g.ld64(a + 0x10u), fb = g.ld64(b + 0x10u);
                result = fb < fa ? bySign(sign, 1) : fa < fb ? bySign(sign, -1) : 0;
            }
        }
    }
    ret(ctx, static_cast<uint32_t>(result));
}
