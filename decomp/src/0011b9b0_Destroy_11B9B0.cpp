// 0x11B9B0 Destroy_11B9B0(obj, flags): a destructor: vtables +0x3C = 0x68B0D0 and +0x34 = 0x68B0F0,
// func_1FEC30 (0x1FEC30)(obj + 0x38, member) for the members at +0x44, func_1FEB08
// (0x1FEB08) on +0x44, +0x4C, +0x54, the member
// destructors func_1FEFB0 (0x1FEFB0)(member, 2) in reverse order, then the base destructor func_13C210
// (0x13C210)(obj,
// flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11B9B0, Destroy_11B9B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68B0D0u);
    g.st32(obj + 0x34, 0x68B0F0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x54});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x54, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x4C, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
