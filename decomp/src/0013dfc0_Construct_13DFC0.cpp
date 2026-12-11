// 0x13DFC0 Construct_13DFC0(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), +0xE4 = 0,
// vtables +0x3C = 0x68FDD0, +0x34 = 0x68FDF0, +0x84 = 0x68FC70, +0x48 = 0x68FCB0, the members at +0xEC, +0xF4, +0xFC,
// +0x104, +0x10C, +0x114 set up (func_1FEF98 (0x1FEF98)), func_107C30 (0x107C30)(obj + 0x4C, 2), +0xE8 =
// func_108298 (0x108298)(func_107B60 (0x107B60)(obj + 0x4C)), +0xE0 = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13DFC0, Construct_13DFC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0xE4, 0);
    g.st32(o + 0x3C, 0x68FDD0u);
    g.st32(o + 0x34, 0x68FDF0u);
    g.st32(o + 0x84, 0x68FC70u);
    g.st32(o + 0x48, 0x68FCB0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xEC, 0x68FC70u, 0x68FDF0u});
    for (uint32_t at = 0xF4; at <= 0x114; at += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    call(rdram, ctx, runtime, 0x107C30u, {o + 0x4C, 2});
    const uint32_t r = call(rdram, ctx, runtime, 0x107B60u, {o + 0x4C});
    g.st32(o + 0xE8, call(rdram, ctx, runtime, 0x108298u, {r}));
    g.st32(o + 0xE0, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
