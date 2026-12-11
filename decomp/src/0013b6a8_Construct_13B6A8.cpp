// 0x13B6A8 Construct_13B6A8(obj, x): a constructor: the base constructor func_13C168 (0x13C168)(obj, x),
// +0x44 = 0, the member at +0x48 (vtable 0x68F600, set up by func_107A68 (0x107A68)(obj + 0x4C)), vtables +0x3C =
// 0x68F548, +0x84 = 0x68F3E8, +0x34 = 0x68F568, +0x48 = 0x68F428, the member at +0x88 set up (func_13BDE8
// (0x13BDE8)),
// +0xC4 = 0, +0xD0 = 1, then func_13B750 (0x13B750)(obj, x, 1); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B6A8, Construct_13B6A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(o + 0x44, 0);
    g.st32(o + 0x48, 0x68F600u);
    call(rdram, ctx, runtime, 0x107A68u, {o + 0x4C});
    g.st32(o + 0x3C, 0x68F548u);
    g.st32(o + 0x84, 0x68F3E8u);
    g.st32(o + 0x34, 0x68F568u);
    g.st32(o + 0x48, 0x68F428u);
    call(rdram, ctx, runtime, 0x13BDE8u, {o + 0x88, 0x68F3E8u, 0x68F568u});
    g.st32(o + 0xC4, 0);
    g.st32(o + 0xD0, 1);
    call(rdram, ctx, runtime, 0x13B750u, {o, x, 1});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
