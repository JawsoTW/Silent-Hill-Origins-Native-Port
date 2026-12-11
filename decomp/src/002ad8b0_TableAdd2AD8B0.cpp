// 0x2AD8B0 TableAdd2AD8B0 (tab, key, val): i = the first free (0) key slot among the tab->+0xC used ones (keys at tab->+8),
// or that count; full (i == the capacity tab->+0x10): returns 0. i == count grows the count; then keys[i] = key,
// vals[i] (tab->+0x14) = val; returns tab
#include "decomp_d.h"

PS2X_DECOMP(0x2AD8B0, TableAdd2AD8B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0), key = arg(ctx, 1), val = arg(ctx, 2);
    const uint32_t n = g.ld32(tab + 0xC);
    uint32_t i = 0;
    if (n != 0)
    {
        uint32_t p = g.ld32(tab + 8);
        while (g.ld32(p) != 0)
        {
            ++i;
            if (i >= n)
                break;
            p += 4;
        }
    }
    if (i == g.ld32(tab + 0x10))
    {
        ret(ctx, 0);
        return;
    }
    if (i == g.ld32(tab + 0xC))
        g.st32(tab + 0xC, i + 1);
    g.st32((i << 2) + g.ld32(tab + 8), key);
    g.st32((i << 2) + g.ld32(tab + 0x14), val);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
