// 0x162928 StepDriftAndSparks(obj, dt f12): while obj->+0x1D28 is set: the drift obj->+0x1DA0 =
// obj->+0x1D94 * (obj->+0x1D14 * dt / obj->+0x1D10) is added to the 600 points at obj + 0x44; the 8 sparks at
// obj + 0x1C70 (0x14 bytes: time, live flag, ...) age by dt * obj->+0x1D20 and die at 5.0; the timer obj->+0x1D04
// counts down by dt and at 0 restarts at 1/3 and starts the last free spark (0x166E28(spark, &n), then its +0x10 =
// 1, +0xC = 0, and the timer is divided by n); returns 0 or what that call returned (obj + 0x44 when off)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x162928, StepDriftAndSparks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = farg(ctx, 0);
    const Frame frame(ctx, 0x50);
    if (g.ld32(obj + 0x1D28) == 0)
    {
        ret(ctx, obj + 0x44);
        return;
    }
    const float k = FPU_DIV_S(FPU_MUL_S(g.ldf(obj + 0x1D14), dt), g.ldf(obj + 0x1D10));
    {
        const float dx = FPU_MUL_S(g.ldf(obj + 0x1D94), k), dy = FPU_MUL_S(g.ldf(obj + 0x1D98), k);
        const float dz = FPU_MUL_S(g.ldf(obj + 0x1D9C), k);
        g.stf(obj + 0x1DA0, dx);
        g.stf(obj + 0x1DA4, dy);
        g.stf(obj + 0x1DA8, dz);
    }
    for (uint32_t p = obj + 0x44, i = 0; i < 600; ++i, p += 12)
    {
        const float px = g.ldf(p + 0), py = g.ldf(p + 4), pz = g.ldf(p + 8);
        g.stf(p + 0, FPU_ADD_S(px, g.ldf(obj + 0x1DA0)));
        g.stf(p + 4, FPU_ADD_S(py, g.ldf(obj + 0x1DA4)));
        g.stf(p + 8, FPU_ADD_S(pz, g.ldf(obj + 0x1DA8)));
    }
    const uint32_t sparks = obj + 0x1C70;
    for (uint32_t i = 0; i < 8; ++i)
    {
        const uint32_t sp = sparks + i * 0x14;
        if (g.ld32(sp + 4) == 0)
            continue;
        const float t = FPU_ADD_S(g.ldf(sp), FPU_MUL_S(dt, g.ldf(obj + 0x1D20)));
        g.stf(sp, t);
        if (setCC(ctx, FPU_C_LE_S(5.0f, t)))
            g.st32(sp + 4, 0);
    }
    const float timer = FPU_SUB_S(g.ldf(obj + 0x1D04), dt);
    g.stf(obj + 0x1D04, timer);
    ctx->f[0] = timer;
    if (!setCC(ctx, FPU_C_LE_S(timer, 0.0f)))
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = asFloat(0x3EAAAAABu);
    g.stf(obj + 0x1D04, ctx->f[0]);
    uint32_t spark = 0;
    for (uint32_t i = 0; i < 8; ++i)
        if (g.ld32(sparks + 4 + i * 0x14) == 0)
            spark = obj + 0x1C64 + i * 0x14;
    if (spark == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(frame.at(0), 1);
    call(rdram, ctx, runtime, 0x166E28u, {spark, frame.at(0)});
    if (reg64(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(spark + 0x10, 1);
    g.st32(spark + 0xC, 0);
    const float n = FPU_CVT_S_W(g.ld32(frame.at(0)));
    ctx->f[0] = FPU_DIV_S(g.ldf(obj + 0x1D04), n);
    g.stf(obj + 0x1D04, ctx->f[0]);
    retVoid(ctx);
}
