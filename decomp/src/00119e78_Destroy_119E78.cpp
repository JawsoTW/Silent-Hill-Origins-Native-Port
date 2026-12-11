// 0x119E78 Destroy_119E78(obj, flags): a destructor: vtables +0x3C = 0x68AE70 and +0x34 = 0x68AE90, func_1FEB08
// (0x1FEB08) on the members at +0x98, +0xA0, +0xA8, +0xB0, +0xB8, the member destructors func_1FEFB0
// (0x1FEFB0)(member, 2) in reverse order, then the base destructor func_111978 (0x111978)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x119E78, Destroy_119E78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68AE70u);
    g.st32(obj + 0x34, 0x68AE90u);
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x98});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xA0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xA8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xB0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xB8});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xB8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xB0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xA8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xA0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x98, 2});
    call(rdram, ctx, runtime, 0x111978u, {obj, flags});
    retVoid(ctx);
}
