// 0x31A2D8 StrRev16(s): reverses the string of 16-bit characters s in place (0x3177B0 strrev's twin). Returns s.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x31A2D8, StrRev16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    uint32_t len = 0;
    if (g.ld16(s) != 0)
        for (uint32_t p = s;;)
        {
            p += 2;
            ++len;
            if (g.ld16(p) == 0)
                break;
        }
    int32_t j = static_cast<int32_t>(len) - 1;
    if (j <= 0)
        return ret(ctx, s);
    int32_t i = 0;
    uint32_t a = s, b = s + (static_cast<uint32_t>(j) << 1);
    do
    {
        const uint16_t cb = g.ld16(b);
        ++i;
        const uint16_t ca = g.ld16(a);
        --j;
        g.st16(a, cb);
        g.st16(b, ca);
        a += 2;
        b -= 2;
    } while (i < j);
    ret(ctx, s);
}
