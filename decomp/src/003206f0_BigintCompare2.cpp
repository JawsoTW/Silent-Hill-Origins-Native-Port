// 0x3206F0 BigintCompare2(a, b): the math library's own copy of __mcmp (see 0x2A0200 BigintCompare): compares two
// big integers (word count at +0x10, words from +0x14, lowest first). Returns the count difference if the counts
// differ, else -1 / 0 / 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3206F0, BigintCompare2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t nb = g.ld32(b + 0x10);
    const uint32_t d = g.ld32(a + 0x10) - nb;
    if (d != 0)
        return ret(ctx, d);
    const uint32_t first = a + 0x14;
    uint32_t pa = first + nb * 4, pb = b + 0x14 + nb * 4;
    do
    {
        pa -= 4;
        pb -= 4;
        const uint32_t wa = g.ld32(pa), wb = g.ld32(pb);
        if (wa != wb)
            return ret(ctx, wa < wb ? 0xFFFFFFFFu : 1u);
    } while (first < pa);
    ret(ctx, 0);
}
