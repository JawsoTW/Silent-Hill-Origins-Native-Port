// 0x1A8C08 CollectCell_1A8C08(obj, x, y): the map at obj[0] {+4 count, +8 entries (0x30 bytes), +0x14 width (u16),
// +0x18 cells (u16), +0x1C lists (u16, ended by 0xFFFF)}: each entry index in cell (x, y)'s list is appended (as an
// entry pointer, or 0 when out of range or without entries) to the pointers at obj+4 (count at obj+0x204).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8C08, CollectCell_1A8C08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t x = arg(ctx, 1) & 0xFFFFu, y = arg(ctx, 2) & 0xFFFFu;
    const uint32_t map = g.ld32(obj);
    const uint32_t cell = g.ld16(((g.ld16(map + 0x14u) * y + x) << 1) + g.ld32(map + 0x18u));
    setReg(ctx, 2, 0xFFFF);
    if (cell == 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    uint32_t at = g.ld32(map + 0x1Cu) + (cell << 1);
    if (at == 0 || g.ld16(at) == 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    do
    {
        const uint32_t m = g.ld32(obj);
        const uint32_t index = g.ld16(at);
        const uint32_t entries = g.ld32(m + 8u);
        at += 2u;
        uint32_t e = 0;
        if (entries != 0 && index < g.ld32(m + 4u))
            e = index * 0x30u + entries;
        const uint32_t n = g.ld32(obj + 0x204u);
        g.st32(obj + 4u + (n << 2), e);
        g.st32(obj + 0x204u, n + 1u);
        setReg(ctx, 2, n + 1u);
    } while (g.ld16(at) != 0xFFFFu);
    setReg(ctx, 3, 0xFFFF);
    retVoid(ctx);
}
