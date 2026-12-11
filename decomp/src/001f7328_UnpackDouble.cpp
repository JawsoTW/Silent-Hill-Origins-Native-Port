// 0x1F7328 UnpackDouble(d, out): libgcc's soft-float __unpack_d: splits the double at d into out = {class +0, sign +4,
// exponent +8, fraction +0x10 (64-bit)}. Class: 0/1 NaN (quiet = 1), 2 zero, 3 normal, 4 infinity. This build treats
// denormals as zero. Returns the class (1 for both NaN kinds).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F7328, UnpackDouble, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 1);
    const uint64_t v = g.ld64(arg(ctx, 0));
    const uint64_t frac = v & 0xFFFFFFFFFFFFFull;
    const uint32_t exp = static_cast<uint32_t>(v >> 52) & 0x7FFu;
    g.st32(out + 4, static_cast<uint32_t>(v >> 63));
    if (exp == 0)
    {
        g.st32(out, 2);
        return ret(ctx, 2);
    }
    if (exp == 0x7FF)
    {
        if (frac == 0)
        {
            g.st32(out, 4);
            return ret(ctx, 4);
        }
        g.st32(out, (frac & (1ull << 51)) ? 1u : 0u);
        g.st64(out + 0x10, frac);
        return ret(ctx, 1);
    }
    g.st64(out + 0x10, (frac << 8) | (1ull << 60));
    g.st32(out + 8, exp - 0x3FFu);
    g.st32(out, 3);
    ret(ctx, 3);
}
