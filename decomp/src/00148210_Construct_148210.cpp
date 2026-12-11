// 0x148210 Construct_148210(obj): a constructor: the base constructor func_147960 (0x147960)(obj), vtables
// +0x3C = 0x691508, +0x84 = 0x6913A8, +0x34 = 0x691528, +0x48 = 0x6913E8, the members at +0xE0, +0xE8, +0xF0, +0xF8,
// +0x100, +0x108, +0x110, +0x118 set up (func_1FEF98 (0x1FEF98)), +0x138 = 1.0f, and +0x120 .. +0x134, +0x13C ..
// +0x144 = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x148210, Construct_148210, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x147960u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x691508u);
    g.st32(o + 0x84, 0x6913A8u);
    g.st32(o + 0x34, 0x691528u);
    g.st32(o + 0x48, 0x6913E8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0xE0, 0x6913A8u, 0x691528u});
    for (uint32_t at = 0xE8; at <= 0x118; at += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    ctx->f[0] = 1.0f;
    g.st32(o + 0x120, 0);
    g.stf(o + 0x138, 1.0f);
    for (const uint32_t at : {0x124u, 0x128u, 0x12Cu, 0x130u, 0x134u, 0x13Cu, 0x140u, 0x144u})
        g.st32(o + at, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
