// 0x24F120 RwStrupr(s): turns the 0x20-case letters of s into lower case in place (s may be NULL); returns s.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24F120, RwStrupr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
        return ret(ctx, s);
    int32_t ch = static_cast<int8_t>(g.ld8(s));
    setReg64(ctx, 3, reg64(ctx, 4));
    if (ch == 0)
        return ret(ctx, s);
    uint32_t p = s;
    for (;;)
    {
        setReg(ctx, 5, static_cast<uint32_t>(ch));
        if (static_cast<uint32_t>(ch - 0x61) < 26u)
            g.st8(p, static_cast<uint8_t>(ch - 0x20));
        p++;
        ch = static_cast<int8_t>(g.ld8(p));
        if (ch == 0)
            break;
    }
    setReg(ctx, 3, p);
    return ret(ctx, s);
}
