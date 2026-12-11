// 0x111890 Construct_111890(obj, x): a constructor: the base constructor func_13C168 (0x13C168)(obj, x),
// +0x44, +0x48, +0x50 .. +0x5C = 0, vtables +0x3C = 0x68A7F8 and +0x34 = 0x68A818, the members at +0x60, +0x68, +0x70
// set up (func_1FEF98 (0x1FEF98)), +0x7C = 1.0f, +0x80 = 0.2f, +0x84 = +0x88 = 1, +0x78 = 0, +0x4C = the list
// *0x33830C and obj added to it (func_113B48 (0x113B48)), then func_107A18 (0x107A18)(0x68A7B0) when func_1FE338
// (0x1FE338)(x, 0x68A7A0) is set; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x111890, Construct_111890, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C168u);
    for (const uint32_t at : {0x44u, 0x48u, 0x50u, 0x54u, 0x58u, 0x5Cu})
        g.st32(o + at, 0);
    g.st32(o + 0x3C, 0x68A7F8u);
    g.st32(o + 0x34, 0x68A818u);
    for (const uint32_t at : {0x60u, 0x68u, 0x70u})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    ctx->f[0] = 1.0f;
    ctx->f[1] = 0.2f;
    g.stf(o + 0x7C, 1.0f);
    g.stf(o + 0x80, 0.2f);
    g.st32(o + 0x88, 1);
    g.st32(o + 0x78, 0);
    g.st32(o + 0x84, 1);
    const uint32_t list = g.ld32(0x33830Cu);
    g.st32(o + 0x4C, list);
    setReg(ctx, 3, 1);
    call(rdram, ctx, runtime, 0x113B48u, {list, o});
    if (call(rdram, ctx, runtime, 0x1FE338u, {x, 0x68A7A0u}) != 0)
        call(rdram, ctx, runtime, 0x107A18u, {0x68A7B0u});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
