// 0x141E08 Destroy_141E08(obj, flags): a destructor: vtables +0x3C = 0x690C70 and +0x34 = 0x690C90,
// func_1FEC30 (0x1FEC30)(obj + 0x38, message) for the messages 0x6BF880, 0x6B46A0, 0x6B4500, 0x6B4508 and the member
// +0x6C, func_1FEB08 (0x1FEB08) and the member destructor func_1FEFB0 (0x1FEFB0)(.., 2) on +0x6C, then the base
// destructor func_140688 (0x140688)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x141E08, Destroy_141E08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x690C70u);
    g.st32(obj + 0x34, 0x690C90u);
    for (const uint32_t msg : {0x6BF880u, 0x6B46A0u, 0x6B4500u, 0x6B4508u, obj + 0x6C})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, msg});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x6C});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x6C, 2});
    call(rdram, ctx, runtime, 0x140688u, {obj, flags});
    retVoid(ctx);
}
