// 0x127030 StartJump_127030(obj, target, f12, f13): unless the body obj + 0x44 says yes to its method +0xB0
// (target): the jump time +0xECC = f13, gravity +0xEC8 = -5, the start speed +0xED0 = (f12 - (-2.5 * f13) * f13) /
// f13 and
// the target point (12 bytes) goes to +0xEE0; returns the target's first 8 bytes as the code leaves them in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x127030, StartJump_127030, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), target = arg(ctx, 1);
    const float height = ctx->f[12], time = ctx->f[13];
    const uint32_t body = obj + 0x44;
    const uint32_t vtable = g.ld32(body + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {body + delta, target, body});
    if (reg(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    ctx->f[0] = asFloat(0xC0200000u); // -2.5
    ctx->f[1] = asFloat(0xC0A00000u); // -5
    ctx->f[0] = FPU_MUL_S(time, ctx->f[0]);
    g.stf(obj + 0xECC, time);
    g.stf(obj + 0xEC8, ctx->f[1]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], time);
    ctx->f[0] = FPU_SUB_S(height, ctx->f[0]);
    if (time == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    ctx->f[0] = FPU_DIV_S(ctx->f[0], time);
    g.stf(obj + 0xED0, ctx->f[0]);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0xEE0 + i, g.ld32(target + i));
    setReg64(ctx, 2, static_cast<uint64_t>(g.ld32(target + 4)) << 32 | g.ld32(target)); // ldl / ldr
    retVoid(ctx);
}
