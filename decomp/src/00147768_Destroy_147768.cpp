// 0x147768 Destroy_147768(obj, flags): a destructor: vtables +0x3C = 0x6910C8 and +0x34 = 0x6910E8,
// func_1FEC30 (0x1FEC30)(obj + 0x38, obj + 0x44), func_1FEB08 (0x1FEB08)(obj + 0x44), frees +0x4C and +0x50
// (func_2022E0 (0x2022E0)), the member destructor func_1FEFB0 (0x1FEFB0)(obj + 0x44, 2), then the base destructor
// func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x147768, Destroy_147768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x6910C8u);
    g.st32(obj + 0x34, 0x6910E8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x4C)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x50)});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
