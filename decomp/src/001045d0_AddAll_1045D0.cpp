// 0x1045D0 AddAll_1045D0(obj, x): the opposite of ReleaseAll_105900: unless +0x20 is set, for each of the
// obj->+4 groups (12 bytes each at obj->+8: {count, ?, items of 0x80 bytes}) and each of its items, the model m =
// item->+0x60 is added with func_199548 (0x199548)(*0x338BC4, x, m, -1, 3), func_2AD350 (0x2AD350)(m->+0x24, m),
// func_2AD0B8 (0x2AD0B8)(m->+0x24, m, 1) and func_2ACEE0 (0x2ACEE0)(m->+0x24, m, item->+0x78 (16 bits)); then +0x20 =
// 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1045D0, AddAll_1045D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    if (g.ld32(obj + 0x20) != 0)
    {
        ret(ctx, g.ld32(obj + 0x20));
        return;
    }
    const uint32_t mgr = g.ld32(0x338BC4u);
    const auto item = [&](uint32_t i, uint32_t j) { return g.ld32(g.ld32(obj + 8) + i * 12 + 8) + j * 0x80; };
    for (uint32_t i = 0; i < g.ld32(obj + 4); ++i)
    {
        for (uint32_t j = 0; j < g.ld32(g.ld32(obj + 8) + i * 12); ++j)
        {
            call(rdram, ctx, runtime, 0x199548u, {mgr, x, g.ld32(item(i, j) + 0x60), 0xFFFFFFFFu, 3});
            uint32_t model = g.ld32(item(i, j) + 0x60);
            call(rdram, ctx, runtime, 0x2AD350u, {g.ld32(model + 0x24), model});
            model = g.ld32(item(i, j) + 0x60);
            call(rdram, ctx, runtime, 0x2AD0B8u, {g.ld32(model + 0x24), model, 1});
            const uint32_t it = item(i, j);
            model = g.ld32(it + 0x60);
            call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(model + 0x24), model, g.ld16(it + 0x78)});
        }
    }
    g.st32(obj + 0x20, 1);
    ret(ctx, 1);
}
