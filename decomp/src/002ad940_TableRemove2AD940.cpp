// 0x2AD940 TableRemove2AD940 (tab, key): clears the first key slot (tab->+8, tab->+0xC used) equal to key (all 64 bits of the
// register against the sign-extended word); when it was the last used one the count drops to its index. 1 when
// found, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2AD940, TableRemove2AD940, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0);
    const uint64_t key = reg64(ctx, 5);
    uint32_t n = g.ld32(tab + 0xC);
    if (n == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t p = g.ld32(tab + 8);
    for (uint32_t i = 0;; ++i, p += 4)
    {
        if (sext(g.ld32(p)) == key)
        {
            g.st32(p, 0);
            if (i + 1 == n)
                g.st32(tab + 0xC, i);
            ret(ctx, 1);
            return;
        }
        n = g.ld32(tab + 0xC);
        if (i + 1 >= n)
            break;
    }
    ret(ctx, 0);
}
