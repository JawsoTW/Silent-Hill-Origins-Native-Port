// 0x13D9B0 Construct_13D9B0(obj, x): the type words +0x3C = 0x68FDD0, +0x48 = 0x68FCB0, +0x84 = 0x68FC70,
// +0x34 = 0x68FDF0; the six handles +0xEC, +0xF4, +0xFC, +0x104, +0x10C, +0x114 are each added to the list at +0x38
// (func_1FEC30 (0x1FEC30)) and set up (func_1FEB08 (0x1FEB08)); a +0xE8 is released (func_1081F0 (0x1081F0)(+0xE8,
// 3))
// and cleared; then the handles get func_1FEFB0 (0x1FEFB0)(h, 2) last to first, and func_13B858 (0x13B858)(obj, x)
// finishes; returns what that returns
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13D9B0, Construct_13D9B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t handles[] = {0xEC, 0xF4, 0xFC, 0x104, 0x10C, 0x114};
    g.st32(obj + 0x3C, 0x68FDD0u);
    g.st32(obj + 0x48, 0x68FCB0u);
    g.st32(obj + 0x84, 0x68FC70u);
    g.st32(obj + 0x34, 0x68FDF0u);
    for (const uint32_t h : handles)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + h});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + h});
    }
    if (g.ld32(obj + 0xE8) != 0)
    {
        call(rdram, ctx, runtime, 0x1081F0u, {g.ld32(obj + 0xE8), 3});
        g.st32(obj + 0xE8, 0);
    }
    for (uint32_t i = 6; i-- > 0;)
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + handles[i], 2});
    (static_cast<void>(call(rdram, ctx, runtime, 0x13B858u, {obj, x})), retVoid(ctx));
}
