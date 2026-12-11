// 0x1922D0 StepTowardTarget(t, dt f12): t = {+0 target, +4 value, +8 length, +0xC speed, +0x10 time}:
// time += dt; once the length is 0 or more and the time has reached it, memset (0x3124F4)(t, 0, 0x14) and returns
// what that returns; else, unless value is already the target, value moves by speed * dt toward the target without
// passing it (f0 = the new value)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1922D0, StepTowardTarget, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 0);
    float dt = farg(ctx, 0);
    const float time = FPU_ADD_S(g.ldf(t + 0x10), dt);
    const float len = g.ldf(t + 8);
    g.stf(t + 0x10, time);
    ctx->f[0] = time;
    if (setCC(ctx, FPU_C_LE_S(0.0f, len)) && setCC(ctx, FPU_C_LE_S(len, time)))
    {
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0x14u);
        call(rdram, ctx, runtime, 0x3124F4u);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, 0);
    const float value = g.ldf(t + 4), target = g.ldf(t + 0);
    if (setCC(ctx, FPU_C_EQ_S(value, target)))
    {
        retVoid(ctx);
        return;
    }
    const float step = FPU_MUL_S(dt, g.ldf(t + 0xC));
    float out = target;
    if (setCC(ctx, FPU_C_LT_S(step, 0.0f)))
    {
        const float next = FPU_ADD_S(value, step);
        if (setCC(ctx, FPU_C_LT_S(target, next)))
            out = next;
    }
    else
    {
        const float next = FPU_ADD_S(value, step);
        if (setCC(ctx, FPU_C_LT_S(next, target)))
            out = next;
    }
    g.stf(t + 4, out);
    ctx->f[0] = out;
    retVoid(ctx);
}
