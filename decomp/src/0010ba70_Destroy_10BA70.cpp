// 0x10BA70 Destroy_10BA70(obj, flags): a destructor: vtables +0x3C = 0x689DC8 and +0x34 = 0x689DE8,
// func_1FEC30 (0x1FEC30)(obj + 0x38, x) for the message 0x6F8880 and the members +0x44 and +0x4C, func_1FEB08
// (0x1FEB08) on +0x44 and +0x4C, frees +0x54 (func_2022E0 (0x2022E0)), the member destructors func_1FEFB0 (0x1FEFB0)
// (member, 2) on +0x4C and +0x44, then the base destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10BA70, Destroy_10BA70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x689DC8u);
    g.st32(obj + 0x34, 0x689DE8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x54)});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x4C, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
