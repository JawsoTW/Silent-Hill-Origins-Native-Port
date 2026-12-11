// 0x147078 Destroy_147078(obj, flags): a destructor: vtables +0x3C = 0x691000 and +0x34 = 0x691020; when
// obj->+0x54 is set func_199668 (0x199668)(*0x338BC4, it) and func_2D6E18 (0x2D6E18)(it); func_1FEC30 (0x1FEC30)(obj
// +
// 0x38, 0x6F8888), func_1FF188 (0x1FF188)(obj + 0x38, 0), func_1FC470 (0x1FC470)(obj + 4, 0), and frees obj
// (func_2022E0 (0x2022E0)) when flags & 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x147078, Destroy_147078, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x691000u);
    g.st32(obj + 0x34, 0x691020u);
    const uint32_t item = g.ld32(obj + 0x54);
    if (item != 0)
    {
        call(rdram, ctx, runtime, 0x199668u, {g.ld32(0x338BC4u), item});
        call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0x54)});
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8888u});
    call(rdram, ctx, runtime, 0x1FF188u, {obj + 0x38, 0});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    setReg(ctx, 2, flags & 1);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
