// 0x1CC5A8 StepBlinkTimers(obj, dt in f12): only while the count at obj+0x2A0 is below 4. In the "on" phase (flag
// obj+0x294 set) the time at +0x298 grows by dt; at 0.2 the count goes up by 1 and both times and the flag are
// cleared. In the "off" phase the time at +0x29C grows by dt; at 0.16 the flag is set and both times cleared.
// Returns the new count / 1 when a phase ends, else the flag; f0 = the time (0 after a reset).
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1CC5A8, StepBlinkTimers, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const uint32_t count = g.ld32(obj + 0x2A0u);
    if (static_cast<int32_t>(count) >= 4)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t on = g.ld32(obj + 0x294u);
    if (on != 0)
    {
        const float t = add_s(g.ldf(obj + 0x298u), dt);
        g.stf(obj + 0x298u, t);
        ctx->f[0] = t;
        if (!le_s(fbits(0x3E4CCCCDu), t))
        {
            ret(ctx, on);
            return;
        }
        g.st32(obj + 0x2A0u, count + 1u);
        g.st32(obj + 0x298u, 0);
        g.st32(obj + 0x29Cu, 0);
        g.st32(obj + 0x294u, 0);
        ctx->f[0] = 0.0f;
        ret(ctx, count + 1u);
        return;
    }
    const float t = add_s(g.ldf(obj + 0x29Cu), dt);
    g.stf(obj + 0x29Cu, t);
    ctx->f[0] = t;
    if (!le_s(fbits(0x3E23D70Au), t))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0x294u, 1);
    g.st32(obj + 0x298u, 0);
    g.st32(obj + 0x29Cu, 0);
    ctx->f[0] = 0.0f;
    ret(ctx, 1);
}
