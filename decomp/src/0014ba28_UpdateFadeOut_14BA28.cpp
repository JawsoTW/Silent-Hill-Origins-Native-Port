// 0x14BA28 UpdateFadeOut_14BA28(obj, dt): while a clump +0x20 is held its fade time +0x50 grows by dt. From 0.5 on
// it is let go: func_14D3D0 (0x14D3D0)(obj), RpClumpForAllAtomics_255168 (0x255168)(clump, 0x14CF08, {0, 0, obj +
// 0x100}),
// the +0x54 frames at +0xE0 are destroyed (RwFrameDestroy_226348 (0x226348)) and both lists cleared, then the 0x18
// bytes at
// +0x20 move to +0x38 and +0x20 is cleared. Before that the fade level is 1, falling as 1 - (t - 0.25) * 4 after
// 0.25;
// it goes to the atomics (0x255168 with 0x14B818 and {level, 0, dt, obj + 0x60}), to func_1DD808 (0x1DD808)(clump,
// level * 255) and, scaling the colour +0x124, to func_257128 (0x257128)(+0x120, colour). Then func_14BC58
// (0x14BC58)(obj,
// dt) and func_104738 (0x104738)(+0x14) when set.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x14BA28, UpdateFadeOut_14BA28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xA0);
    if (g.ld32(obj + 0x20) != 0)
    {
        const float half = 0.5f;
        ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x50), dt);
        g.stf(obj + 0x50, ctx->f[0]);
        if (setCC(ctx, FPU_C_OLE_S(half, ctx->f[0])))
        {
            const uint32_t walk = frame.at(0);
            call(rdram, ctx, runtime, 0x14D3D0u, {obj});
            g.st32(walk + 0, 0);
            g.st32(walk + 4, 0);
            g.st32(walk + 8, obj + 0x100);
            call(rdram, ctx, runtime, 0x255168u, {g.ld32(obj + 0x20), 0x14CF08u, walk});
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x54)); ++i)
            {
                call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0xE0 + 4 * i)});
                g.st32(obj + 0xE0 + 4 * i, 0);
                g.st32(obj + 0x100 + 4 * i, 0);
            }
            for (uint32_t i = 0; i < 0x18; i += 4)
                g.st32(obj + 0x38 + i, g.ld32(obj + 0x20 + i));
            call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x20, 0, 0x18});
        }
        else
        {
            const uint32_t fade = frame.at(0x10), colour = frame.at(0x20);
            const float quarter = 0.25f, one = 1.0f;
            g.st32(fade + 0xC, obj + 0x60);
            g.stf(fade + 8, dt);
            g.st32(fade + 4, 0);
            if (setCC(ctx, FPU_C_OLT_S(quarter, ctx->f[0])))
                g.stf(fade, FPU_SUB_S(one, FPU_MUL_S(FPU_SUB_S(ctx->f[0], quarter), 4.0f)));
            else
                g.stf(fade, one);
            call(rdram, ctx, runtime, 0x255168u, {g.ld32(obj + 0x20), 0x14B818u, fade});
            const int32_t alpha = cvtWS(FPU_MUL_S(g.ldf(fade), 255.0f));
            call(rdram, ctx, runtime, 0x1DD808u, {g.ld32(obj + 0x20), static_cast<uint32_t>(alpha)});
            for (uint32_t i = 0; i < 0x10; i += 4)
                g.st32(colour + i, g.ld32(obj + 0x124 + i));
            const float level = g.ldf(fade);
            for (uint32_t i = 0; i < 0x10; i += 4)
                g.stf(colour + i, FPU_MUL_S(g.ldf(colour + i), level));
            call(rdram, ctx, runtime, 0x257128u, {g.ld32(obj + 0x120), colour});
        }
    }
    ctx->f[12] = dt;
    uint32_t v0 = call(rdram, ctx, runtime, 0x14BC58u, {obj});
    const uint32_t owner = g.ld32(obj + 0x14);
    setReg(ctx, 4, owner);
    if (owner != 0)
        v0 = call(rdram, ctx, runtime, 0x104738u, {owner});
    ret(ctx, v0);
}
