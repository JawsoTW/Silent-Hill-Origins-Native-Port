// 0x13B858 Destroy_13B858(obj, flags): a destructor: +0x40 = 0, vtables +0x3C = 0x68F548, +0x48 = 0x68F428,
// +0x84 = 0x68F3E8, +0x34 = 0x68F568; the message 0x6F8880 unregistered from obj + 0x38 (func_1FEC30 (0x1FEC30)) when
// func_107B60 (0x107B60)(obj + 0x4C) is set, func_13B9B8 (0x13B9B8)(obj, obj->+0xC), func_2557E0 (0x2557E0)(obj->
// +0xC4) when +0xD4 is set, +0xC4 = 0, func_107AB8 (0x107AB8)(obj + 0x4C, 0), +0x48 = 0x68F600, then the base
// destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B858, Destroy_13B858, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x3C, 0x68F548u);
    g.st32(obj + 0x48, 0x68F428u);
    g.st32(obj + 0x84, 0x68F3E8u);
    g.st32(obj + 0x34, 0x68F568u);
    setReg(ctx, 6, 0x68F3E8u); // a2/a3 still hold vtables at the call, as in the game
    setReg(ctx, 7, 0x68F568u);
    const uint32_t r = call(rdram, ctx, runtime, 0x107B60u, {obj + 0x4C});
    setReg(ctx, 5, 0x700000u);
    if (r != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x13B9B8u, {obj, g.ld32(obj + 0xC)});
    if (g.ld32(obj + 0xD4) != 0)
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(obj + 0xC4)});
    g.st32(obj + 0xC4, 0);
    call(rdram, ctx, runtime, 0x107AB8u, {obj + 0x4C, 0});
    g.st32(obj + 0x48, 0x68F600u);
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
