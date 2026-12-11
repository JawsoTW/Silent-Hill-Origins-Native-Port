// 0x320DF0 FindChar16N(s, c, n): looks for the 16-bit character c in s (n characters): returns its address, or 0.
// Kept exactly as the game's code: it checks 4 at a time (always at least the first 4), then the ones after the
// group end one apart from the next (character i of the tail skipped). n < 4 searches until c turns up.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x320DF0, FindChar16N, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0), c = arg(ctx, 1) & 0xFFFFu, n = arg(ctx, 2);
    uint32_t i = 0, p = s;
    do
    {
        for (uint32_t k = 0; k < 4; ++k)
            if (g.ld16(p + k * 2) == c)
            {
                if (p + k * 2 == s)
                    setReg64(ctx, 2, reg64(ctx, 4)); // a0 untouched
                else
                    setReg(ctx, 2, p + k * 2);
                return retVoid(ctx);
            }
        i += 4;
        p += 8;
    } while (!(n - 4 < i));
    ++i;
    for (uint32_t q = s + i * 2; !(n < i); q += 2)
    {
        ++i;
        if (g.ld16(q) == c)
            return ret(ctx, q);
    }
    ret(ctx, 0);
}
