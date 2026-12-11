// 0x135EA0 UpdateStamina_135EA0(player, dt): the rate of recovery comes from the height of the current entry
// (func_1A09B8 (0x1A09B8) with method 0xE8 of the vtable +0x34 when +0x320 +0x83C has bit 19, else func_1A08C0
// (0x1A08C0)): +0x1BD0 normally, +0x1BD4 above +0x1BDC, +0x1BD8 above +0x1BE0 (that one also drains) or when method
// 0x178
// answers. The hold timer +0x1ACC runs down by dt * rate and at 0 refills +0x1ABC from +0x1AC0; the delay +0x1AB4
// runs
// down by dt. The level at 0x6B426C is 1, or +0x1AD8 while the hold timer runs. With no delay and the state +0x1B84
// not
// 10: drain (DecreaseFloat1ABC_137950 (0x137950), dt * +0x1AC4) or recovery (AddFloat1ABCUpTo1AC0_1379A0 (0x1379A0),
// dt * +0x1AC8, while +0x1ABC is above 0), a drain of 0x6B4264 * +0x1ADC * dt while the flags at 0x6B4250 / 0x6B4254
// /
// 0x6B427C are all set, and when method 0x48 of the part +0x44 (vtable +0x48) starts an action (+0x1AB8 was 0)
// outside
// states 1-3 and 9 (IsState1To3Or9_137A98 (0x137A98)), a drain of +0x1AE0 * method 0xA0's answer. +0x1AB8 keeps the
// answer.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x135EA0, UpdateStamina_135EA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const uint32_t entry = frame.at(0);
    const uint32_t state = player + 0x320;
    if (((g.ld32(state + 0x83C) >> 19) & 1) != 0)
    {
        const uint32_t vtableE = g.ld32(player + 0x34);
        const int32_t deltaE = static_cast<int16_t>(g.ld16(vtableE + 0xE8));
        const uint32_t methodE = g.ld32(vtableE + 0xEC);
        setReg(ctx, 3, vtableE);
        setReg(ctx, 2, methodE);
        call(rdram, ctx, runtime, methodE, {player + deltaE});
        call(rdram, ctx, runtime, 0x1A09B8u, {state, reg(ctx, 2), entry});
    }
    else
        call(rdram, ctx, runtime, 0x1A08C0u, {state, entry});
    const float height = g.ldf(entry + 8);
    ctx->f[1] = height;
    bool draining = false;
    float rate = g.ldf(player + 0x1BD0);
    ctx->f[0] = g.ldf(player + 0x1BE0);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], height)))
    {
        draining = true;
        rate = g.ldf(player + 0x1BD8);
    }
    else
    {
        ctx->f[0] = g.ldf(player + 0x1BDC);
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], height)))
            rate = g.ldf(player + 0x1BD4);
    }
    const uint32_t vtableRun = g.ld32(player + 0x34);
    const int32_t deltaRun = static_cast<int16_t>(g.ld16(vtableRun + 0x178));
    const uint32_t methodRun = g.ld32(vtableRun + 0x17C);
    setReg(ctx, 3, vtableRun);
    setReg(ctx, 2, methodRun);
    call(rdram, ctx, runtime, methodRun, {player + deltaRun});
    if (reg(ctx, 2) != 0)
        rate = g.ldf(player + 0x1BD8);
    const float zero = 0.0f;
    const float hold = g.ldf(player + 0x1ACC);
    if (setCC(ctx, FPU_C_OLT_S(zero, hold)))
    {
        ctx->f[0] = FPU_SUB_S(hold, FPU_MUL_S(dt, rate));
        g.stf(player + 0x1ACC, ctx->f[0]);
        if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], zero)))
        {
            ctx->f[0] = g.ldf(player + 0x1AC0);
            g.stf(player + 0x1ACC, zero);
            g.stf(player + 0x1ABC, ctx->f[0]);
        }
    }
    ctx->f[0] = g.ldf(player + 0x1AB4);
    if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])))
    {
        ctx->f[0] = FPU_SUB_S(ctx->f[0], dt);
        g.stf(player + 0x1AB4, ctx->f[0]);
    }
    const uint32_t globals = 0x6B4238u;
    g.stf(globals + 0x34, 1.0f);
    ctx->f[0] = g.ldf(player + 0x1AB4);
    if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])))
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(player + 0x1B84) == 0xA)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = g.ldf(player + 0x1ACC);
    if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])))
    {
        ctx->f[0] = g.ldf(player + 0x1AD8);
        g.stf(globals + 0x34, ctx->f[0]);
        ret(ctx, 1);
        return;
    }
    if (draining)
    {
        ctx->f[12] = FPU_MUL_S(dt, g.ldf(player + 0x1AC4));
        call(rdram, ctx, runtime, 0x137950u, {player});
    }
    else
    {
        ctx->f[0] = g.ldf(player + 0x1ABC);
        if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])))
        {
            ctx->f[12] = FPU_MUL_S(dt, g.ldf(player + 0x1AC8));
            call(rdram, ctx, runtime, 0x1379A0u, {player});
        }
    }
    if (g.ld32(globals + 0x1C) != 0 && g.ld32(globals + 0x18) != 0 && g.ld32(globals + 0x44) != 0)
    {
        ctx->f[0] = g.ldf(player + 0x1ADC);
        ctx->f[12] = FPU_MUL_S(FPU_MUL_S(g.ldf(globals + 0x2C), ctx->f[0]), dt);
        call(rdram, ctx, runtime, 0x137950u, {player});
    }
    const uint32_t vtableAct = g.ld32(player + 0x44 + 0x4);
    const int32_t deltaAct = static_cast<int16_t>(g.ld16(vtableAct + 0x48));
    const uint32_t methodAct = g.ld32(vtableAct + 0x4C);
    setReg(ctx, 3, vtableAct);
    setReg(ctx, 2, methodAct);
    call(rdram, ctx, runtime, methodAct, {player + 0x44 + deltaAct});
    const uint32_t action = reg(ctx, 2);
    if (action == 0)
    {
        g.st32(player + 0x1AB8, 0);
        ret(ctx, 0);
        return;
    }
    uint32_t v0 = g.ld32(player + 0x1AB8);
    if (v0 == 0)
    {
        v0 = call(rdram, ctx, runtime, 0x137A98u, {player});
        if (v0 == 0)
        {
            const uint32_t vtableCost = g.ld32(player + 0x44 + 0x4);
            const int32_t deltaCost = static_cast<int16_t>(g.ld16(vtableCost + 0xA0));
            const uint32_t methodCost = g.ld32(vtableCost + 0xA4);
            setReg(ctx, 2, vtableCost);
            setReg(ctx, 3, methodCost);
            call(rdram, ctx, runtime, methodCost, {player + 0x44 + deltaCost});
            ctx->f[12] = FPU_MUL_S(g.ldf(player + 0x1AE0), ctx->f[0]);
            v0 = call(rdram, ctx, runtime, 0x137950u, {player});
        }
    }
    g.st32(player + 0x1AB8, action);
    ret(ctx, v0);
}
