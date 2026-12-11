// 0x114B60 Destroy_114B60(obj, flags): a destructor: vtables +0x3C = 0x68AB88 and +0x34 = 0x68ABA8,
// func_1FEB08 (0x1FEB08) on the members at +0xD0 and +0xD8, their destructors func_1FEFB0 (0x1FEFB0)(member, 2)
// (+0xD8 first), then the base destructor func_111978 (0x111978)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x114B60, Destroy_114B60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68AB88u);
    g.st32(obj + 0x34, 0x68ABA8u);
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xD0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xD8});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xD8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xD0, 2});
    call(rdram, ctx, runtime, 0x111978u, {obj, flags});
    retVoid(ctx);
}
