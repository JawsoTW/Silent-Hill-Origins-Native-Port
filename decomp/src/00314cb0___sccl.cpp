// 0x314CB0 __sccl (tab, fmt) (newlib scanf): builds the 256-entry character class table for a %[ conversion from fmt (just past the '['):
// a leading '^' negates; every listed character and a-z style range gets the "in" value (ranges whose end is ']' or below
// the start mean a plain '-'); stops at ']' (returns the pointer past it) or at the end of the string (returns the pointer
// to the 0). Characters are signed bytes, as in the game
#include "decomp_d.h"

PS2X_DECOMP(0x314CB0, __sccl, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0);
    uint32_t fmt = arg(ctx, 1);
    int32_t c = static_cast<int8_t>(g.ld8(fmt++));
    uint8_t v = 0;
    if (c == '^')
    {
        c = static_cast<int8_t>(g.ld8(fmt++));
        v = 1;
    }
    for (int32_t k = 255; k >= 0; --k)
        g.st8(tab + static_cast<uint32_t>(k), v);
    if (c == 0)
    {
        ret(ctx, fmt - 1);
        return;
    }
    v = static_cast<uint8_t>(1 - v);
    for (;;)
    {
        g.st8(tab + static_cast<uint32_t>(c), v);
    next:
        const int32_t n = static_cast<int8_t>(g.ld8(fmt++));
        if (n == '-')
        {
            const int32_t end = static_cast<int8_t>(g.ld8(fmt));
            if (end == ']' || end < c)
            {
                c = '-';
                continue;
            }
            ++fmt;
            do
            {
                ++c;
                g.st8(tab + static_cast<uint32_t>(c), v);
            } while (c < end);
            goto next;
        }
        if (n == 0)
        {
            ret(ctx, fmt - 1);
            return;
        }
        if (n == ']')
        {
            ret(ctx, fmt);
            return;
        }
        c = n;
    }
}
