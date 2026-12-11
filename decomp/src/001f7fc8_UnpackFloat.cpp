// 0x1F7FC8 UnpackFloat(&f, out): gcc soft-float fp-bit unpack_f (no denormals): out {+0 class, +4 sign, +8
// exponent, +0xC fraction}. Exponent 0: zero (class 2). 0xFF: infinity (4) when the fraction is 0, else a NaN
// whose class is 1 when fraction bit 20 is set, else 0 (fraction kept). Otherwise normal (3): exponent - 127,
// fraction << 7 with the hidden bit at 0x40000000. Returns the class (for NaNs: the bit test).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F7FC8, UnpackFloat, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t bits = g.ld32(arg(ctx, 0)), out = arg(ctx, 1);
    const uint32_t fraction = bits & 0x7FFFFFu, sign = bits >> 31, exponent = (bits >> 23) & 0xFFu;
    setReg(ctx, 4, sign);
    setReg(ctx, 6, exponent);
    setReg(ctx, 3, fraction);
    g.st32(out + 4u, sign);
    if (exponent == 0)
    {
        g.st32(out, 2); // zero
        ret(ctx, 2);
        return;
    }
    if (exponent == 0xFFu)
    {
        if (fraction == 0)
        {
            g.st32(out, 4); // infinity
            ret(ctx, 4);
            return;
        }
        const uint32_t quiet = fraction & 0x100000u;
        g.st32(out, quiet != 0 ? 1u : 0u); // quiet / signalling NaN
        g.st32(out + 0xCu, fraction);
        ret(ctx, quiet != 0 ? 1u : 0u);
        return;
    }
    const uint32_t mantissa = (fraction << 7) | 0x40000000u;
    setReg(ctx, 3, mantissa);
    setReg(ctx, 4, exponent - 127u);
    g.st32(out + 0xCu, mantissa);
    g.st32(out + 8u, exponent - 127u);
    g.st32(out, 3); // normal
    ret(ctx, 3);
}
