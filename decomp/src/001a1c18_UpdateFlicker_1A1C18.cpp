// 0x1A1C18 UpdateFlicker_1A1C18(obj, other, f12 dt): while the effect is on (+0x1338) and the other side's flag
// (other + 0xCBC) is clear, picks a target between +0x1320 and +0x1324 from other's +0xC20 inside +0x1328..+0x132C,
// moves it by a random -1..1 (0x316030) and clamps it, adds a random share of (target - target), as the game does,
// keeps it at 0 or more and raises the timer +0x134C to it. +0x1338 = other's flag. Then the timers +0x134C,
// +0x1348 and +0x13A0 count down by dt and stop at 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// each timer counts down through a stack pair {left, 0} and keeps the larger, as the game does
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A1C18, UpdateFlicker_1A1C18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), other = arg(ctx, 1) + 0x40u;
    const float dt = ctx->f[12];
    const float scale = asFloat(0x30000000u); // 2^-31
    Frame f(ctx, 0x70);
    setReg(ctx, 5, other); // the game moves a1 to other's fields first
    const uint32_t flag = g.ld32(other + 0xC7Cu);
    if (g.ld32(obj + 0x1338u) != 0 && flag == 0)
    {
        const float lo = g.ldf(obj + 0x1328u), hi = g.ldf(obj + 0x132Cu), low = g.ldf(obj + 0x1320u);
        const float t = FPU_DIV_S(FPU_SUB_S(g.ldf(other + 0xBE0u), lo), FPU_SUB_S(hi, lo));
        float target = FPU_ADD_S(low, FPU_MUL_S(FPU_SUB_S(g.ldf(obj + 0x1324u), low), t));
        {
            const float r = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {}))), scale);
            target = FPU_ADD_S(target, FPU_ADD_S(FPU_ADD_S(r, r), -1.0f));
        }
        const float min = g.ldf(obj + 0x1320u), max = g.ldf(obj + 0x1324u);
        if (FPU_C_OLT_S(target, min))
            target = min;
        else if (FPU_C_OLT_S(max, target))
            target = max;
        const float r = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {}))), scale);
        float level = FPU_ADD_S(target, FPU_MUL_S(r, FPU_SUB_S(target, target)));
        ctx->f[3] = 0.0f;
        if (FPU_C_OLT_S(level, 0.0f))
            level = 0.0f;
        const float now = g.ldf(obj + 0x134Cu);
        g.stf(obj + 0x134Cu, FPU_C_OLT_S(level, now) ? now : level);
    }
    const float timer = g.ldf(obj + 0x134Cu);
    g.st32(obj + 0x1338u, flag);
    auto countDown = [&](uint32_t pair, float value)
    {
        const float left = FPU_SUB_S(value, dt);
        g.stf(f.at(pair), left);
        g.st32(f.at(pair + 4u), 0);
        const uint32_t pick = FPU_C_OLT_S(left, 0.0f) ? f.at(pair + 4u) : f.at(pair);
        return pick;
    };
    const uint32_t p0 = countDown(0, timer);
    setReg(ctx, 4, p0);
    const float t1 = g.ldf(obj + 0x1348u);
    const uint32_t p1 = countDown(8u, t1);
    g.stf(obj + 0x134Cu, g.ldf(p0));
    const float t2 = g.ldf(obj + 0x13A0u);
    const uint32_t p2 = countDown(0x10u, t2);
    ctx->f[1] = g.ldf(p1);
    g.stf(obj + 0x1348u, ctx->f[1]);
    ctx->f[0] = g.ldf(p2);
    g.stf(obj + 0x13A0u, ctx->f[0]);
    ctx->f[2] = 0.0f;
    setReg(ctx, 3, f.at(0x14u));
    ret(ctx, p2);
}
