// 0x25F7A8 MorphDataSize(obj): 0 without flag 0x1000000 at +8; else 0x10 plus, for each entry of the list at obj + the
// offset in 0x6B41B0 ({count, entries...}), 8 + entry's +8 - (entry's +0x20 - entry).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25F7A8, MorphDataSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flag = g.ld32(obj + 8u) & 0x1000000u;
    setReg(ctx, 3, 0x1000000u);
    setReg(ctx, 6, 0);
    if (flag == 0)
        return ret(ctx, 0);
    const uint32_t list = g.ld32(obj + g.ld32(0x6B41B0u));
    const uint32_t count = g.ld32(list);
    setReg(ctx, 9, count);
    setReg(ctx, 8, 0);
    uint32_t size = 0x10u;
    if (count == 0)
    {
        setReg(ctx, 2, list);
        setReg(ctx, 6, size);
        return ret(ctx, size);
    }
    uint32_t at = list + 4u, i = 0;
    for (;;)
    {
        const uint32_t entry = g.ld32(at);
        size += 8u;
        i++;
        at += 4u;
        const uint32_t start = g.ld32(entry + 0x20u) - entry;
        const uint32_t part = g.ld32(entry + 8u) - start;
        size += part;
        setReg(ctx, 4, entry);
        setReg(ctx, 3, start);
        setReg(ctx, 2, part);
        setReg(ctx, 5, i < count ? 1u : 0u);
        if (!(i < count))
            break;
    }
    setReg(ctx, 8, i);
    setReg(ctx, 7, at);
    setReg(ctx, 6, size);
    return ret(ctx, size);
}
