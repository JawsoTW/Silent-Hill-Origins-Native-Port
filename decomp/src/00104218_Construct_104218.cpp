// 0x104218 Construct_104218(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), vtables
// +0x84 = 0x6895D8, +0x34 = 0x689758, +0x3C = 0x689738, +0x48 = 0x689618, the members at +0xDC, +0xE4, +0xEC, +0xF4
// set up (func_1FEF98 (0x1FEF98)), +0xFC, +0x100, +0x110, +0x114 = 0, +0x10C, +0x104, +0x108 = 1, then +0xD8 =
// func_108298 (0x108298)(func_107B60 (0x107B60)(obj + 0x4C)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x104218, Construct_104218, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x84, 0x6895D8u);
    g.st32(o + 0x34, 0x689758u);
    g.st32(o + 0x3C, 0x689738u);
    g.st32(o + 0x48, 0x689618u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xDC, 0x6895D8u, 0x689758u});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xE4});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xEC});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xF4});
    g.st32(o + 0xFC, 0);
    g.st32(o + 0x100, 0);
    g.st32(o + 0x110, 0);
    g.st32(o + 0x114, 0);
    g.st32(o + 0x10C, 1);
    g.st32(o + 0x104, 1);
    g.st32(o + 0x108, 1);
    const uint32_t r = call(rdram, ctx, runtime, 0x107B60u, {o + 0x4C});
    g.st32(o + 0xD8, call(rdram, ctx, runtime, 0x108298u, {r}));
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
