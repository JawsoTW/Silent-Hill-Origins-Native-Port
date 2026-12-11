// 0x11BBC8 Destroy_11BBC8(obj, flags): a destructor: vtables +0x3C = 0x68B010 and +0x34 = 0x68B030,
// func_1FEB08 (0x1FEB08) on the members at +0x98 and +0xA0, their destructors func_1FEFB0 (0x1FEFB0)(member, 2)
// (+0xA0 first), then the base destructor func_111978 (0x111978)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11BBC8, Destroy_11BBC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68B010u);
    g.st32(obj + 0x34, 0x68B030u);
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x98});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xA0});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xA0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x98, 2});
    call(rdram, ctx, runtime, 0x111978u, {obj, flags});
    retVoid(ctx);
}
