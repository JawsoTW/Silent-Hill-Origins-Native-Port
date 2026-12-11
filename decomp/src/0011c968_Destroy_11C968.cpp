// 0x11C968 Destroy_11C968(obj, flags): a destructor: vtables +0x3C = 0x68B2D0 and +0x34 = 0x68B2F0, obj removed from
// the list *0x33830C (func_113C58 (0x113C58)) when +0x50 is set, func_1FEB08
// (0x1FEB08) on the members at +0xD0, +0xD8, +0xE0, +0xE8, the member destructors func_1FEFB0
// (0x1FEFB0)(member, 2) in reverse order, then the base destructor func_111978 (0x111978)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11C968, Destroy_11C968, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68B2D0u);
    g.st32(obj + 0x34, 0x68B2F0u);
    if (g.ld32(obj + 0x50) != 0)
        call(rdram, ctx, runtime, 0x113C58u, {g.ld32(0x33830Cu), obj});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xD0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xD8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xE0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xE8});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xE8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xE0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xD8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xD0, 2});
    call(rdram, ctx, runtime, 0x111978u, {obj, flags});
    retVoid(ctx);
}
