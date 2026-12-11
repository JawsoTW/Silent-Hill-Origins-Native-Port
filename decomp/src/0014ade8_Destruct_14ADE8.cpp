// 0x14ADE8 Destruct_14ADE8(obj, x): the destructor body: the two vtables 0x691C28 (+0x34) and 0x691C08 (+0x3C)
// go back in, *0x3384DC is cleared when it is obj, func_1FE118 (0x1FE118)(+0x48), func_2022E0 (0x2022E0) for +0x48
// and +0x50, the listeners are taken off with func_1FEC30 (0x1FEC30)(obj + 0x38, it) and freed with func_1FEB08
// (0x1FEB08), func_1FEFB0 (0x1FEFB0)(obj + 0x5C, 2), then the base destructor func_13C210 (0x13C210)(obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14ADE8, Destruct_14ADE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x34, 0x691C28u);
    g.st32(obj + 0x3C, 0x691C08u);
    if (g.ld32(0x3384DCu) == obj)
        g.st32(0x3384DCu, 0);
    const uint32_t list = obj + 0x38, own = obj + 0x5C;
    call(rdram, ctx, runtime, 0x1FE118u, {g.ld32(obj + 0x48)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x48)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x50)});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BEED0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEED0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEED8u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BEEA0u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BEEE0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BEEE0u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, own});
    call(rdram, ctx, runtime, 0x1FEB08u, {own});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8878u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {own, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, x});
    retVoid(ctx);
}
