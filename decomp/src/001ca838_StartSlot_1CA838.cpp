// 0x1CA838 StartSlot_1CA838(obj, i): slot e = obj + i*0x28: +0x2D0 = 1, +0x2CC = obj+0x3A8 (k), +0x2E0 = +0x2E4 = 0,
// +0x2E8 = the float at 0x69FA40 + k*4; obj+0x3CC + k*4 = i; then obj+0x268's method 0x54 (vtable at +0x34) with 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CA838, StartSlot_1CA838, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t e = obj + i * 0x28u;
    g.st32(e + 0x2D0u, 1);
    g.st32(e + 0x2CCu, g.ld32(obj + 0x3A8u));
    g.stf(e + 0x2E4u, 0.0f);
    g.stf(e + 0x2E0u, 0.0f);
    ctx->f[0] = g.ldf((g.ld32(obj + 0x3A8u) << 2) + 0x69FA40u);
    g.stf(e + 0x2E8u, ctx->f[0]);
    g.st32(obj + (g.ld32(obj + 0x3A8u) << 2) + 0x3CCu, i);
    setReg(ctx, 7, e);
    setReg(ctx, 8, e);
    setReg(ctx, 9, e);
    setReg(ctx, 10, i);
    const uint32_t t = g.ld32(obj + 0x268u);
    const uint32_t vt = g.ld32(t + 0x34u);
    call(rdram, ctx, runtime, g.ld32(vt + 0x54u),
         {t + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u)))), 0, t});
    retVoid(ctx);
}
