// 0x148F10 Construct_148F10(obj): a constructor: the base constructor func_147960 (0x147960)(obj), vtables
// +0x3C = 0x691780, +0x84 = 0x691620, +0x34 = 0x6917A0, +0x48 = 0x691660, the members at +0xE0, +0xE8, +0xF0, +0xF8,
// +0x100 set up (func_1FEF98 (0x1FEF98)), +0x120 = 0.1f, +0x184 = 1.0f, and +0x108 .. +0x11C, +0x124, +0x134, +0x180,
// +0x188 = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x148F10, Construct_148F10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x147960u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x691780u);
    g.st32(o + 0x84, 0x691620u);
    g.st32(o + 0x34, 0x6917A0u);
    g.st32(o + 0x48, 0x691660u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xE0, 0x691620u, 0x6917A0u});
    for (uint32_t at = 0xE8; at <= 0x100; at += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    ctx->f[1] = 0.1f;
    ctx->f[0] = 1.0f;
    g.stf(o + 0x120, 0.1f);
    g.stf(o + 0x184, 1.0f);
    for (const uint32_t at : {0x108u, 0x10Cu, 0x110u, 0x114u, 0x118u, 0x11Cu, 0x124u, 0x134u, 0x180u, 0x188u})
        g.st32(o + at, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
