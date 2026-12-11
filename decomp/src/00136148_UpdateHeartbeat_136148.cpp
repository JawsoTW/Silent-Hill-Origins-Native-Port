// 0x136148 UpdateHeartbeat_136148(obj, dt): the low-health heartbeat. With health (+0xBDC / +0xBD8) under full, the
// beat rate
// runs from +0x1AE4 (at full) to +0x1AE8 (at none), kept between them. The timer +0x1AFC counts down by dt; when it
// runs
// out it restarts at 60 / rate, a beat starts (+0x1B04 = 1, +0x1B00 = the time to the second beat by the share at
// 0x3383C4) and the handle at 0x6B4710 is told (NotifyAndRelease_1FF460 (0x1FF460)); when the timer passes +0x1B00
// the
// second beat starts (+0x1B08 = 1, the handle at 0x6B4718). Each beat fades by dt * +0x1B20 * rate, its pulse being
// 1 + cos((beat - 0.5) * 2 pi) (Cosf26C3A0_26C3A0 (0x26C3A0)); the stronger pulse, scaled down above +0x1B1C health
// (none from half health), times +0x1B24 * rate / 2 (up to 255) goes to SetGlobal33E710_1E48E8 (0x1E48E8). At full
// health the timer is cleared and 0 is sent.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x136148, UpdateHeartbeat_136148, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x50);
    const uint32_t msg = frame.at(0);
    const float one = 1.0f, zero = 0.0f, half = 0.5f;
    const float maxHealth = g.ldf(obj + 0xBD8);
    if (maxHealth == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    const float health = FPU_DIV_S(g.ldf(obj + 0xBDC), maxHealth);
    if (!setCC(ctx, FPU_C_LT_S(health, one)))
    {
        g.st32(obj + 0x1AFC, 0);
        call(rdram, ctx, runtime, 0x1E48E8u, {0});
        retVoid(ctx);
        return;
    }
    const float hurt = FPU_DIV_S(FPU_SUB_S(health, one), -1.0f);
    const float slow = g.ldf(obj + 0x1AE4), fast = g.ldf(obj + 0x1AE8);
    const float wanted = FPU_ADD_S(slow, FPU_MUL_S(FPU_SUB_S(fast, slow), hurt));
    float rate = slow;
    if (!setCC(ctx, FPU_C_LE_S(wanted, slow)))
    {
        rate = wanted;
        if (setCC(ctx, FPU_C_LE_S(fast, wanted)))
            rate = fast;
    }
    auto tell = [&](uint32_t handle) {
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(msg, handle);
            g.st32(msg + 4, 0);
            call(rdram, ctx, runtime, 0x1FF460u, {msg});
        }
    };
    if (setCC(ctx, FPU_C_LT_S(zero, rate)))
    {
        const float timer = FPU_SUB_S(g.ldf(obj + 0x1AFC), dt);
        g.stf(obj + 0x1AFC, timer);
        if (setCC(ctx, FPU_C_LE_S(timer, zero)))
        {
            const float period = FPU_DIV_S(asFloat(0x42700000u), rate); // 60
            g.stf(obj + 0x1AFC, period);
            g.stf(obj + 0x1B04, one);
            g.stf(obj + 0x1B00, FPU_MUL_S(FPU_SUB_S(one, g.ldf(0x3383C4u)), period));
            tell(g.ld32(0x6B4710u));
        }
        else if (setCC(ctx, FPU_C_LT_S(timer, g.ldf(obj + 0x1B00))))
        {
            const uint32_t handle = g.ld32(0x6B4718u);
            setReg(ctx, 5, handle);
            tell(handle);
            g.st32(obj + 0x1B00, 0);
            g.stf(obj + 0x1B08, one);
        }
    }
    const float fade = FPU_MUL_S(FPU_MUL_S(dt, g.ldf(obj + 0x1B20)), rate);
    float pulse = zero;
    for (uint32_t beat : {0x1B04u, 0x1B08u})
    {
        if (!setCC(ctx, FPU_C_LT_S(zero, g.ldf(obj + beat))))
            continue;
        const float left = FPU_SUB_S(g.ldf(obj + beat), fade);
        g.stf(obj + beat, left);
        if (setCC(ctx, FPU_C_LT_S(left, zero)))
            g.stf(obj + beat, zero);
        const float turn = FPU_MUL_S(FPU_SUB_S(g.ldf(obj + beat), half), asFloat(0x40490FDAu)); // pi
        ctx->f[12] = FPU_ADD_S(turn, turn);
        call(rdram, ctx, runtime, 0x26C3A0u);
        const float wave = FPU_ADD_S(ctx->f[0], one);
        if (setCC(ctx, FPU_C_LT_S(pulse, wave)))
            pulse = wave;
    }
    if (setCC(ctx, FPU_C_LT_S(health, half)))
    {
        const float low = g.ldf(obj + 0x1B1C);
        if (low == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        float scale = FPU_DIV_S(FPU_SUB_S(low, health), low);
        if (setCC(ctx, FPU_C_LT_S(one, scale)))
            scale = one;
        if (setCC(ctx, FPU_C_LT_S(scale, zero)))
            scale = zero;
        pulse = FPU_MUL_S(pulse, scale);
    }
    else
    {
        pulse = zero;
    }
    const float level = FPU_MUL_S(FPU_MUL_S(FPU_MUL_S(pulse, g.ldf(obj + 0x1B24)), rate), half);
    ctx->f[1] = asFloat(static_cast<uint32_t>(cvtWS(level)));
    const int32_t value = cvtWS(level);
    call(rdram, ctx, runtime, 0x1E48E8u, {value < 0x100 ? static_cast<uint32_t>(value) : 0xFFu});
    retVoid(ctx);
}
