// 0x105A10 FindItemById60(obj, id): obj = {.., count +4, groups +8}; each 12-byte group = {n +0, .., items +8 (0x80
// bytes each)}: the +0x70 of the first item whose +0x60 is id (whole register compared), or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x105A10, FindItemById60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t groups = g.ld32(obj + 4);
    if (groups == 0)
        return ret(ctx, 0);
    uint32_t grp = g.ld32(obj + 8);
    for (uint64_t gi = 0;;)
    {
        const uint32_t n = g.ld32(grp);
        if (n != 0)
        {
            uint32_t item = g.ld32(grp + 8);
            for (uint64_t i = 0;; item += 0x80)
            {
                const uint32_t id = g.ld32(item + 0x60);
                ++i;
                if (sext(id) == reg64(ctx, 5))
                    return ret(ctx, g.ld32(item + 0x70));
                if (!(i < sext(n))) // counts compared unsigned as 64-bit registers
                    break;
            }
        }
        ++gi;
        grp += 0xC;
        if (!(gi < sext(groups)))
            return ret(ctx, 0);
    }
}
