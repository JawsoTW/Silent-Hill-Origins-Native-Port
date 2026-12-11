// 0x10EAE0 SetSpeech_10EAE0(obj, f12): +0x18 = f12 clamped to 0..1 and func_180DA8 (0x180DA8)(obj, f12 = it);
// then every one of the 0x40 voices (0x2C bytes from obj + 0x20) with a sound +4 gets f12 = obj->+0x10 (float) times
// func_10ECA8 (0x10ECA8)(obj, sound->+4)'s float times the voice's +0x20, which goes to its channel +0->+0x58 while
// *0x3382F4 is set, with func_2D9D48 (0x2D9D48)(channel->+0x48, 5, 1) when that is set; returns 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10EAE0, SetSpeech_10EAE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = 1.0f;
    ctx->f[1] = 0.0f;
    if (!setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[12])))
    {
        const bool below = setCC(ctx, FPU_C_OLT_S(ctx->f[12], ctx->f[1]));
        ctx->f[0] = below ? ctx->f[1] : ctx->f[12];
    }
    ctx->f[12] = ctx->f[0];
    g.stf(obj + 0x18, ctx->f[0]);
    call(rdram, ctx, runtime, 0x180DA8u, {obj});
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + 0x2C * i, sound = g.ld32(voice + 4);
        if (sound == 0)
            continue;
        call(rdram, ctx, runtime, 0x10ECA8u, {obj, g.ld32(sound + 4)});
        ctx->f[1] = g.ldf(obj + 0x10);
        ctx->f[2] = g.ldf(voice + 0x20);
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
        ctx->f[12] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
        const uint32_t channel = g.ld32(voice);
        if (channel == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        g.stf(channel + 0x58, ctx->f[12]);
        const uint32_t stream = g.ld32(g.ld32(voice) + 0x48);
        setReg(ctx, 5, 5);
        if (stream != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {stream, 5, 1});
    }
    ret(ctx, 0);
}
