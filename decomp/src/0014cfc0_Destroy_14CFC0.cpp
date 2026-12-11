// 0x14CFC0 Destroy_14CFC0(obj, flags): a destructor: vtable +4 = 0x691E48, func_14D3D0 (0x14D3D0)(obj),
// func_2577D0 (0x2577D0)(obj->+0x120), the message 0x6F8908 unregistered from obj (func_1FEC30 (0x1FEC30)),
// func_14C950 (0x14C950)(obj, part) for the parts at +8, +0x20, +0x38, each of the obj->+0x158 items at +0x15C
// released (func_104320 (0x104320)(item, 3) when set) and cleared, +0x158 = 0, then the base destructor func_1FF188
// (0x1FF188)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14CFC0, Destroy_14CFC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 4, 0x691E48u);
    call(rdram, ctx, runtime, 0x14D3D0u, {obj});
    call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(obj + 0x120)});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8908u});
    for (const uint32_t at : {8u, 0x20u, 0x38u})
        call(rdram, ctx, runtime, 0x14C950u, {obj, obj + at});
    setReg(ctx, 2, g.ld32(obj + 0x158));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x158)); ++i)
    {
        const uint32_t slot = obj + 0x15C + static_cast<uint32_t>(i) * 4;
        if (g.ld32(slot) != 0)
            call(rdram, ctx, runtime, 0x104320u, {g.ld32(slot), 3});
        g.st32(slot, 0);
        setReg(ctx, 2, 0);
    }
    g.st32(obj + 0x158, 0);
    call(rdram, ctx, runtime, 0x1FF188u, {obj, flags});
    retVoid(ctx);
}
