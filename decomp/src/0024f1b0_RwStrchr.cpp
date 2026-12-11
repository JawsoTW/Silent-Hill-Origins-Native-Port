// 0x24F1B0 RwStrchr(s, c): the first c in s (the end 0 counts when c is 0), or NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24F1B0, RwStrchr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t c = static_cast<int8_t>(reg(ctx, 5));
    setReg(ctx, 5, static_cast<uint32_t>(c));
    uint32_t s = arg(ctx, 0);
    for (;;)
    {
        const int32_t ch = static_cast<int8_t>(g.ld8(s));
        setReg(ctx, 3, static_cast<uint32_t>(ch));
        if (ch == c)
        {
            setReg(ctx, 4, s);
            return ret(ctx, s);
        }
        s++;
        if (ch == 0)
            break;
    }
    setReg(ctx, 4, s);
    return ret(ctx, 0);
}
