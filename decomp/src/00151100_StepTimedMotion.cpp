// 0x151100 StepTimedMotion(unused, m, dt f12): only while m->+0x4C is set and the timer m->+0x28 is above
// 0, by mode m->+0x40: 1: value +0xC += rate +0x14 * dt; 2: unless the value is already at or past the limit +0x10
// (when the limit is above 0), value and total +0x18 both += rate * dt; 3: position +0/+4/+8 += velocity
// +0x34/+0x38/+0x3C * dt; then the value is held at the limit (when that is above 0); in every case the timer goes
// down by dt, and when it drops below 0, m->+0x4C is cleared unless m->+0xD4 is set; returns 1 for modes below 3, 3
// for
// the others, 2 when the timer was not running, or m->+0xD4 when it read it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x151100, StepTimedMotion, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 1);
    const float dt = farg(ctx, 0);
    const uint32_t on = g.ld32(m + 0x4C);
    if (on == 0)
    {
        ret(ctx, on);
        return;
    }
    uint32_t v0 = 2;
    if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(m + 0x28))))
    {
        const int32_t mode = static_cast<int32_t>(g.ld32(m + 0x40));
        v0 = mode < 3 ? 1u : 3u;
        if (mode == 1)
        {
            g.stf(m + 0xC, FPU_ADD_S(g.ldf(m + 0xC), FPU_MUL_S(g.ldf(m + 0x14), dt)));
        }
        else if (mode == 2)
        {
            const float limit = g.ldf(m + 0x10);
            bool move = setCC(ctx, FPU_C_LE_S(limit, 0.0f));
            if (!move)
                move = setCC(ctx, FPU_C_LT_S(g.ldf(m + 0xC), limit));
            if (move)
            {
                const float step = FPU_MUL_S(g.ldf(m + 0x14), dt);
                const float total = FPU_ADD_S(g.ldf(m + 0x18), step);
                const float value = FPU_ADD_S(g.ldf(m + 0xC), step);
                g.stf(m + 0x18, total);
                g.stf(m + 0xC, value);
            }
        }
        else if (mode == 3)
        {
            const float vx = FPU_MUL_S(g.ldf(m + 0x34), dt);
            const float vy = FPU_MUL_S(g.ldf(m + 0x38), dt);
            const float vz = FPU_MUL_S(g.ldf(m + 0x3C), dt);
            const float x = FPU_ADD_S(g.ldf(m + 0), vx);
            const float y = FPU_ADD_S(g.ldf(m + 4), vy);
            const float z = FPU_ADD_S(g.ldf(m + 8), vz);
            g.stf(m + 0, x);
            g.stf(m + 4, y);
            g.stf(m + 8, z);
        }
        const float limit = g.ldf(m + 0x10);
        if (setCC(ctx, FPU_C_LT_S(0.0f, limit)))
        {
            if (setCC(ctx, FPU_C_LT_S(limit, g.ldf(m + 0xC))))
                g.stf(m + 0xC, limit);
        }
    }
    const float timer = FPU_SUB_S(g.ldf(m + 0x28), dt);
    const bool over = setCC(ctx, FPU_C_LT_S(timer, 0.0f));
    g.stf(m + 0x28, timer);
    if (over)
    {
        v0 = g.ld32(m + 0xD4);
        if (v0 == 0)
            g.st32(m + 0x4C, 0);
    }
    ctx->f[0] = timer;
    ret(ctx, v0);
}
