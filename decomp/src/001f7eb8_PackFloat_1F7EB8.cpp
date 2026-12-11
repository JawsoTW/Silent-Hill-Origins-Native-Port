// 0x1F7EB8 PackFloat(unpacked): libgcc's software-float pack_f: builds a float from {+0 class, +4 sign, +8 exponent,
// +0xC fraction (7 guard bits)}. Classes 0/1 (NaN): all-ones exponent, the quiet bit set in the fraction. 2: zero.
// 4: infinity. A number with fraction 0 is zero; below exponent -126 it is denormal (fraction shifted down, nothing
// once 26 or more); from 128 on it is infinity; otherwise biased by 127 and rounded to nearest even (a carry out of
// the top bit raises the exponent). Returns the float in f0 (v0 left 0x7FFFFFFF).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F7EB8, PackFloat, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t unpacked = arg(ctx, 0);
    const uint32_t kind = g.ld32(unpacked), sign = g.ld32(unpacked + 4u);
    uint32_t fraction = g.ld32(unpacked + 0xCu);
    uint32_t exponent = 0;

    if (kind < 2)
    {
        exponent = 0xFF;
        fraction |= 0x100000u;
    }
    else if (kind == 4)
    {
        exponent = 0xFF;
        fraction = 0;
    }
    else if (kind == 2 || fraction == 0)
    {
        fraction = 0;
    }
    else
    {
        const int32_t exp = static_cast<int32_t>(g.ld32(unpacked + 8u));
        if (exp < -126)
        {
            const int32_t shift = -126 - exp;
            fraction = shift < 26 ? fraction >> (shift & 31) : 0u;
            fraction >>= 7;
        }
        else if (exp >= 128)
        {
            exponent = 0xFF;
            fraction = 0;
        }
        else
        {
            exponent = static_cast<uint32_t>(exp + 0x7F);
            if ((fraction & 0x7Fu) != 0x40u)
                fraction += 0x3F;
            else if (fraction & 0x80u)
                fraction += 0x40;
            if (static_cast<int32_t>(fraction) >= 0)
                fraction >>= 7;
            else
            {
                fraction >>= 1;
                ++exponent;
                fraction >>= 7;
            }
        }
    }
    const uint32_t bits = (fraction & 0x7FFFFFu) | (exponent & 0xFFu) << 23 | sign << 31;
    std::memcpy(&ctx->f[0], &bits, 4);
    setReg(ctx, 2, 0x7FFFFFFFu);
    retVoid(ctx);
}
