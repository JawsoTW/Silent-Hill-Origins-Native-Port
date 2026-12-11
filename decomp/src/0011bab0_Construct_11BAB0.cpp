// 0x11BAB0 Construct_11BAB0(obj, x): a constructor: the base constructor func_111890 (0x111890)(obj, x, 1),
// vtables +0x34 = 0x68B030 and +0x3C = 0x68B010, the members at +0x98 and +0xA0 set up (func_1FEF98 (0x1FEF98)) and
// cleared (func_1FEFE0 (0x1FEFE0)(member, 0)), +0x8C = +0x90 = +0x94 = 1, the words +0xA8 .. +0xEC, +0x110, +0x118,
// +0x11C = 0, +0x114 = 1.0f, func_11B380 (0x11B380)(obj, 0), +0xF0 = 0 and +0xF4 = 0.2f; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11BAB0, Construct_11BAB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    call(rdram, ctx, runtime, 0x111890u, {o, arg(ctx, 1), 1});
    g.st32(o + 0x34, 0x68B030u);
    g.st32(o + 0x3C, 0x68B010u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x98});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xA0});
    g.st32(o + 0x94, 1);
    g.st32(o + 0x8C, 1);
    g.st32(o + 0x90, 1);
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x98, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0xA0, 0});
    for (uint32_t at = 0xA8; at <= 0xEC; at += 4)
        g.st32(o + at, 0);
    g.st32(o + 0x110, 0);
    ctx->f[0] = 1.0f;
    g.st32(o + 0x118, 0);
    g.st32(o + 0x11C, 0);
    g.stf(o + 0x114, 1.0f);
    call(rdram, ctx, runtime, 0x11B380u, {o, 0});
    ctx->f[0] = 0.2f;
    g.st32(o + 0xF0, 0);
    g.stf(o + 0xF4, 0.2f);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
