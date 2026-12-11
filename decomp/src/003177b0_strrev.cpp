// 0x3177B0 strrev(s): reverses the string s in place. Returns s.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3177B0, strrev, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    uint32_t len = 0;
    if (g.ld8(s) != 0)
        for (len = 1; g.ld8(s + len) != 0;)
            ++len;
    int32_t j = static_cast<int32_t>(len) - 1;
    if (j <= 0)
        return ret(ctx, s);
    int32_t i = 0;
    uint32_t a = s, b = s + static_cast<uint32_t>(j);
    do
    {
        const uint8_t cb = g.ld8(b);
        ++i;
        const uint8_t ca = g.ld8(a);
        --j;
        g.st8(a, cb);
        g.st8(b, ca);
        ++a;
        --b;
    } while (i < j);
    ret(ctx, s);
}
