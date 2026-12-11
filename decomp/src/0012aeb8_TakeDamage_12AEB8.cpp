// 0x12AEB8 TakeDamage_12AEB8(enemy, damage): while alive (+0xC1C above 0) the damage, times +0x2D58 (then
// reset to 1), is taken (Burn_1268F8 (0x1268F8)); with stages left (+0x2BE0) and none taken yet (+0x2BE4) it is
// capped
// so the health stays at +0x2BD0 of the maximum (+0xC18), at the rate +0xFA0. At 0 health +0x284C = 0 and
// ClearBlock_194D28 (0x194D28)(+0x2AA8). A blood amount +0x28C0 is sent with the position through the reference at
// 0x6B4668 (func_1FF460 (0x1FF460)); +0x2BCC sets +0x2BC8. Below the stage ratio: with a stage running (+0x2BC4) its
// time +0x2BE8 grows by +0x2BDC; otherwise +0x2BE4 counts up and either the enemy dies (+0x2BC4 = 1, the death
// message
// +0xC30 when +0xC36 is above 0, +0xC1C = 0) or the next stage starts (+0x2BE0 counts down unless 11, +0x2BE8 =
// +0x2BD8,
// +0x2BEC = 0, the message +0x2D48). Once dead, the kill counter for the kind +0x2D80 (1 -> 2, 2 -> 0, 3 -> 1;
// GetFloat6BF9A0_17E428 (0x17E428), SetFloat6BF9A0_17E440 (0x17E440)) goes up by one and +0x2D80 = 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x12AEB8, TakeDamage_12AEB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t enemy = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const float zero = 0.0f;
    ctx->f[0] = zero;
    if (!setCC(ctx, FPU_C_OLT_S(zero, g.ldf(enemy + 0xC1C))))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t body = enemy + 0x40;
    float damage = FPU_MUL_S(ctx->f[12], g.ldf(enemy + 0x2D58));
    g.stf(enemy + 0x2D58, 1.0f);
    if (g.ld32(enemy + 0x2BE4) == 0 && g.ld32(enemy + 0x2BE0) != 0)
    {
        const float health = g.ldf(enemy + 0xC1C), rate = g.ldf(enemy + 0xFA0);
        const float floor = FPU_MUL_S(g.ldf(enemy + 0x2BD0), g.ldf(enemy + 0xC18));
        if (setCC(ctx, FPU_C_OLT_S(FPU_SUB_S(health, FPU_MUL_S(damage, rate)), floor)))
        {
            if (rate == 0.0f)
                ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
            damage = FPU_DIV_S(FPU_SUB_S(health, floor), rate);
        }
    }
    ctx->f[12] = damage;
    call(rdram, ctx, runtime, 0x1268F8u, {body});
    if (setCC(ctx, FPU_C_OLE_S(g.ldf(enemy + 0xC1C), zero)))
    {
        g.st32(enemy + 0x284C, 0);
        call(rdram, ctx, runtime, 0x194D28u, {g.ld32(enemy + 0x2AA8)});
    }
    if (setCC(ctx, FPU_C_OLT_S(zero, g.ldf(enemy + 0x28C0))))
    {
        const uint32_t blood = frame.at(0), pair = frame.at(0x20);
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {body});
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(pair + i, g.ld32(pos + i));
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(blood + i, g.ld32(pair + i));
        g.stf(blood + 0x10, g.ldf(enemy + 0x28C0));
        const uint32_t ref = g.ld32(0x6B4668u);
        if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
        {
            g.st32(pair, ref);
            g.st32(pair + 4, blood);
            // a1 / a2: left by the copies
            setReg(ctx, 5, g.ld32(blood + 8));
            setReg(ctx, 6, g.ld32(blood + 8));
            call(rdram, ctx, runtime, 0x1FF460u, {pair});
        }
    }
    if (g.ld32(enemy + 0x2BCC) != 0)
        g.st32(enemy + 0x2BC8, 1);
    const float maxHealth = g.ldf(enemy + 0xC18);
    if (maxHealth == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    const float ratio = FPU_DIV_S(g.ldf(enemy + 0xC1C), maxHealth);
    if (setCC(ctx, FPU_C_OLE_S(ratio, g.ldf(enemy + 0x2BD0))))
    {
        const uint32_t message = frame.at(0);
        if (g.ld32(enemy + 0x2BC4) != 0)
            g.stf(enemy + 0x2BE8, FPU_ADD_S(g.ldf(enemy + 0x2BE8), g.ldf(enemy + 0x2BDC)));
        else
        {
            g.st32(enemy + 0x2BE4, g.ld32(enemy + 0x2BE4) + 1);
            const uint32_t stage = g.ld32(enemy + 0x2BE0);
            if (stage == 0)
            {
                // no stage left: dies
                g.st32(enemy + 0x2BC4, 1);
                if (setCC(ctx, FPU_C_OLT_S(zero, g.ldf(enemy + 0xC1C))) &&
                    static_cast<int16_t>(g.ld16(enemy + 0xC36)) > 0)
                {
                    const uint32_t ref = g.ld32(enemy + 0xC30);
                    g.st32(message, ref);
                    g.st32(message + 4, enemy);
                    if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
                        call(rdram, ctx, runtime, 0x1FF460u, {message});
                }
                g.st32(enemy + 0xC1C, 0);
            }
            else
            {
                if (stage != 11)
                    g.st32(enemy + 0x2BE0, stage - 1);
                g.st32(enemy + 0x2BC4, 1);
                g.stf(enemy + 0x2BE8, g.ldf(enemy + 0x2BD8));
                g.st32(enemy + 0x2BEC, 0);
                const uint32_t ref = g.ld32(enemy + 0x2D48);
                if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
                {
                    g.st32(message, ref);
                    g.st32(message + 4, 0);
                    call(rdram, ctx, runtime, 0x1FF460u, {message});
                }
            }
        }
    }
    ctx->f[0] = zero;
    if (!setCC(ctx, FPU_C_OLE_S(g.ldf(enemy + 0xC1C), zero)))
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t kind = g.ld32(enemy + 0x2D80);
    uint32_t counter = 0x12; // none
    if (kind == 1)
        counter = 2;
    else if (kind == 2)
        counter = 0;
    else if (kind == 3)
        counter = 1;
    uint32_t v0 = 0;
    if (counter != 0x12)
    {
        call(rdram, ctx, runtime, 0x17E428u, {counter});
        ctx->f[12] = FPU_CVT_S_W(cvtWS(ctx->f[0]) + 1);
        v0 = call(rdram, ctx, runtime, 0x17E440u, {counter});
    }
    g.st32(enemy + 0x2D80, 0);
    ret(ctx, v0);
}
