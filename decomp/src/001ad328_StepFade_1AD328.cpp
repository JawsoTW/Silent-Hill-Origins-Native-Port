// 0x1AD328 StepFade_1AD328(fade, dt in f12): the blink timer +0xC runs on by dt and wraps to 0 past 0.75. State
// +0x10: 1 = fading in (+0x1C rises by 8*dt; at 1.0 it stays 1.0, state 2 and the hold time +0x14 = 0), 2 = shown
// (+0x14 counts up by dt), 3 = fading out (+0x1C falls by 8*dt; at 0 state 0, and when +0xBC is set the current
// entry (+0xC0, rows of 0x1C from +0x54) gets its object released through 0x1FF460 unless it is the global
// 0x701A70 or empty). Returns whether the state is not 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1AD328, StepFade_1AD328, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fade = arg(ctx, 0);
    const float dt = ctx->f[12];
    const float blink = FPU_ADD_S(g.ldf(fade + 0xCu), dt);
    g.stf(fade + 0xCu, blink);
    if (FPU_C_OLT_S(0.75f, blink))
        g.st32(fade + 0xCu, 0);
    ctx->f[0] = blink;
    ctx->f[1] = 0.75f;
    const int32_t state = static_cast<int32_t>(g.ld32(fade + 0x10u));
    if (state == 2)
    {
        ctx->f[0] = FPU_ADD_S(g.ldf(fade + 0x14u), dt);
        g.stf(fade + 0x14u, ctx->f[0]);
    }
    else if (state == 1)
    {
        const float step = FPU_MUL_S(dt, 8.0f);
        const float level = FPU_ADD_S(g.ldf(fade + 0x1Cu), step);
        g.stf(fade + 0x1Cu, level);
        ctx->f[0] = step;
        ctx->f[1] = level;
        ctx->f[2] = 1.0f;
        if (FPU_C_OLE_S(1.0f, level))
        {
            g.stf(fade + 0x1Cu, 1.0f);
            g.st32(fade + 0x10u, 2);
            g.st32(fade + 0x14u, 0);
        }
    }
    else if (state == 3)
    {
        const float step = FPU_MUL_S(dt, 8.0f);
        const float level = FPU_SUB_S(g.ldf(fade + 0x1Cu), step);
        g.stf(fade + 0x1Cu, level);
        ctx->f[0] = step;
        ctx->f[1] = level;
        ctx->f[2] = 0.0f;
        if (FPU_C_OLE_S(level, 0.0f))
        {
            const uint32_t release = g.ld32(fade + 0xBCu);
            g.st32(fade + 0x1Cu, 0);
            g.st32(fade + 0x10u, 0);
            if (release != 0)
            {
                const uint32_t entry = g.ld32(fade + g.ld32(fade + 0xC0u) * 0x1Cu + 0x54u);
                if (entry != 0)
                {
                    const uint32_t obj = g.ld32(entry);
                    if (obj != g.ld32(0x701A70u) && g.ld32(obj) != 0)
                    {
                        Frame f(ctx, 0x30);
                        g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1FF460 sees next to the handle
                        {
                            uint64_t q[2];
                            std::memcpy(q, &ctx->r[16], 16);
                            g.st64(f.at(0x20u), q[0]);
                            g.st64(f.at(0x28u), q[1]);
                        }
                        g.st32(f.at(0), obj);
                        g.st32(f.at(4u), 0);
                        setReg(ctx, 3, 0x700000u);
                        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
                    }
                }
            }
        }
    }
    ret(ctx, g.ld32(fade + 0x10u) != 0 ? 1u : 0u);
}
