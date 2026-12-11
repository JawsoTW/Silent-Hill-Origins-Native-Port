// 0x13EEA8 Start_13EEA8(obj): unless +0x380 is set: +0x324 = func_2D6FB0 (0x2D6FB0)(obj), +0x320 = its +0,
// func_2A81F8 (0x2A81F8)(+0x320, obj->+0x310), +0x328 = +0x32C = func_2D6DC0 (0x2D6DC0)(+0x324) (func_2D7000
// (0x2D7000)(+0x324) also called), the item's +0x28 = obj + 0x44 and its model's +8 = obj->+0x330,
// func_2ABC18 (0x2ABC18)(item, 0), func_1995E8 (0x1995E8)(*0x338BC4, obj->+0xC->+0x7C->+0 or 0, item, -1, 1),
// func_198C60 (0x198C60)(*0x338BC4, item, obj + 0x44), func_2D6C00 (0x2D6C00)(item) when item->+0x24 is set,
// func_13F230 (0x13F230)(obj, obj->+0x40 + 0x10), and +0x380 = 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13EEA8, Start_13EEA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x380));
    if (g.ld32(obj + 0x380) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t mgr = g.ld32(0x338BC4u);
    const uint32_t r = call(rdram, ctx, runtime, 0x2D6FB0u, {obj});
    g.st32(obj + 0x324, r);
    g.st32(obj + 0x320, g.ld32(r));
    call(rdram, ctx, runtime, 0x2A81F8u, {g.ld32(r), g.ld32(obj + 0x310)});
    const uint32_t item = call(rdram, ctx, runtime, 0x2D6DC0u, {g.ld32(obj + 0x324)});
    g.st32(obj + 0x328, item);
    call(rdram, ctx, runtime, 0x2D7000u, {g.ld32(obj + 0x324)});
    g.st32(obj + 0x32C, g.ld32(obj + 0x328));
    g.st32(g.ld32(obj + 0x328) + 0x28, obj + 0x44);
    g.st32(g.ld32(g.ld32(obj + 0x328) + 0x10) + 8, g.ld32(obj + 0x330));
    call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(obj + 0x328), 0});
    const uint32_t list = g.ld32(g.ld32(obj + 0xC) + 0x7C);
    call(rdram, ctx, runtime, 0x1995E8u, {mgr, list != 0 ? g.ld32(list) : 0u, g.ld32(obj + 0x32C), 0xFFFFFFFFu, 1});
    call(rdram, ctx, runtime, 0x198C60u, {mgr, g.ld32(obj + 0x32C), obj + 0x44});
    if (g.ld32(g.ld32(obj + 0x328) + 0x24) != 0)
        call(rdram, ctx, runtime, 0x2D6C00u, {g.ld32(obj + 0x328)});
    call(rdram, ctx, runtime, 0x13F230u, {obj, g.ld32(obj + 0x40) + 0x10});
    g.st32(obj + 0x380, 1);
    ret(ctx, 1);
}
