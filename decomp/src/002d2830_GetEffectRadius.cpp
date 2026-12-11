// 0x2D2830 GetEffectRadius (fx): the cached radius e->+0x80 of e = fx->+0x40 when positive; else works it out over its models (+0xC array of
// 0x60-byte models, +0x10 count) as the smallest positive class +0x24 slot (model) + 2 * model->+0x4C below the start value at
// gp-0x7D7C, caches and returns it
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2D2830, GetEffectRadius, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = g.ld32(arg(ctx, 0) + 0x40);
    const float cached = g.ldf(e + 0x80);
    if (lt_s(0.0f, cached))
    {
        ctx->f[0] = cached;
        retVoid(ctx);
        return;
    }
    float best = g.ldf(0x6BB070u - 0x7D7Cu);
    for (uint32_t i = 0; i < g.ld32(e + 0x10); ++i)
    {
        const uint32_t model = g.ld32(e + 0xC) + i * 0x60;
        jal(rdram, ctx, runtime, g.ld32(g.ld32(model + 0x5C) + 0x24), {model});
        const float r = g.ldf(g.ld32(e + 0xC) + i * 0x60 + 0x4C);
        ctx->f[1] = add_s(r, r);
        ctx->f[0] = add_s(ctx->f[0], ctx->f[1]);
        if (lt_s(0.0f, ctx->f[0]) && lt_s(ctx->f[0], best))
            best = ctx->f[0];
    }
    g.stf(e + 0x80, best);
    ctx->f[0] = best;
    ret(ctx, 0); // v0 is left holding the loop test (0)
}
