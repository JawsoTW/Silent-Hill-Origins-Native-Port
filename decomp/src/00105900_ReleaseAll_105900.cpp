// 0x105900 ReleaseAll_105900(obj): when +0x20 is set: for each of the obj->+4 groups (12 bytes each at
// obj->+8: {count, ?, items of 0x80 bytes}) and each of its items, the model item->+0x60 gets func_2AD448 (0x2AD448)
// (model->+0x24, model) and func_199668 (0x199668)(*0x338BC4, model); then +0x20 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x105900, ReleaseAll_105900, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u); // set in the branch delay slot, so also when +0x20 is 0
    if (g.ld32(obj + 0x20) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t mgr = g.ld32(0x338BC4u);
    for (uint32_t i = 0; i < g.ld32(obj + 4); ++i)
    {
        if (g.ld32(g.ld32(obj + 8) + i * 12) == 0)
            continue;
        for (uint32_t j = 0; j < g.ld32(g.ld32(obj + 8) + i * 12); ++j)
        {
            const uint32_t model = g.ld32(g.ld32(g.ld32(obj + 8) + i * 12 + 8) + j * 0x80 + 0x60);
            call(rdram, ctx, runtime, 0x2AD448u, {g.ld32(model + 0x24), model});
            call(rdram, ctx, runtime, 0x199668u, {mgr, g.ld32(g.ld32(g.ld32(obj + 8) + i * 12 + 8) + j * 0x80 + 0x60)});
        }
        setReg(ctx, 2, 0);
    }
    if (g.ld32(obj + 4) != 0)
        setReg(ctx, 2, 0);
    g.st32(obj + 0x20, 0);
    retVoid(ctx);
}
