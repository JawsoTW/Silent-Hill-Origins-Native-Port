// 0x104320 Free_104320(obj, flags): a set models are first released (ReleaseAll_105900 when +0x24 is set), then
// for each of the obj->+4 groups (12 bytes each at obj->+8) and each of its items (0x80 bytes): func_2D7000
// (0x2D7000)
// (item->+0x60->+4), func_2D6E18 (0x2D6E18)(item->+0x60), func_2A9C08 (0x2A9C08)(item->+0x5C); each group's items and
// then
// the groups are freed with func_202350 (0x202350); with flags bit 0 obj itself goes too (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x104320, Free_104320, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    setReg(ctx, 5, g.ld32(obj + 0x24));
    if (g.ld32(obj + 0x24) != 0)
        call(rdram, ctx, runtime, 0x105900u, {obj});
    const auto group = [&](uint32_t i) { return g.ld32(obj + 8) + i * 12; };
    for (uint32_t i = 0; i < g.ld32(obj + 4); ++i)
    {
        for (uint32_t j = 0; j < g.ld32(group(i)); ++j)
        {
            call(rdram, ctx, runtime, 0x2D7000u, {g.ld32(g.ld32(g.ld32(group(i) + 8) + j * 0x80 + 0x60) + 4)});
            call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(g.ld32(group(i) + 8) + j * 0x80 + 0x60)});
            call(rdram, ctx, runtime, 0x2A9C08u, {g.ld32(g.ld32(group(i) + 8) + j * 0x80 + 0x5C)});
        }
        const uint32_t items = g.ld32(group(i) + 8);
        if (items != 0)
            call(rdram, ctx, runtime, 0x202350u, {items});
    }
    setReg(ctx, 2, 0);
    if (g.ld32(obj + 8) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + 8)});
    if ((flags & 1) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
