// 0x153D20 EdgeSounds_153D20(obj): watches the stick value at 0x338600: going above 0.5 (while 0x3385F8 is clear)
// sets 0x3385F8 and calls ToggleSound_1533A0 (0x1533A0)(obj); going below -0.5 (while 0x3385FC is clear) sets
// 0x3385FC and calls StopSound_153450 (0x153450)(obj). Returns 1 when it did one of those; otherwise it clears each
// flag again once the value is back inside (below 0.5 / above -0.5) and returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: the c.lt.s compares follow IEEE rules (NaN, Inf, denormals) where the EE has none (see upper_fpu.h
// and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x153D20, EdgeSounds_153D20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    uint32_t fired = 0;
    ctx->f[1] = 0.5f;
    ctx->f[0] = g.ldf(0x338600u);
    if (lt_s(0.5f, ctx->f[0]))
    {
        const uint32_t up = g.ld32(0x3385F8u);
        ctx->f[1] = g.ldf(0x338600u);
        if (up == 0)
        {
            fired = 1;
            g.st32(0x3385F8u, 1);
            call(rdram, ctx, runtime, 0x1533A0u);
            ctx->f[1] = g.ldf(0x338600u);
        }
    }
    else
        ctx->f[1] = g.ldf(0x338600u);
    ctx->f[0] = -0.5f;
    if (lt_s(ctx->f[1], -0.5f) && g.ld32(0x3385FCu) == 0)
    {
        fired = 1;
        g.st32(0x3385FCu, 1);
        call(rdram, ctx, runtime, 0x153450u, {obj});
    }
    if (fired != 0)
        return ret(ctx, fired);
    if (g.ld32(0x3385F8u) != 0)
    {
        ctx->f[1] = g.ldf(0x338600u);
        ctx->f[0] = 0.5f;
        if (lt_s(ctx->f[1], 0.5f))
            g.st32(0x3385F8u, 0);
    }
    else
        ctx->f[1] = g.ldf(0x338600u);
    if (g.ld32(0x3385FCu) != 0)
    {
        ctx->f[1] = g.ldf(0x338600u);
        ctx->f[0] = -0.5f;
        if (lt_s(-0.5f, ctx->f[1]))
            g.st32(0x3385FCu, 0);
    }
    else
        ctx->f[1] = g.ldf(0x338600u);
    ret(ctx, 0u);
}
