// 0x10BB88 ApplyVoice_10BB88(voice, f12): for a playing voice (+0 channel, +0x28 pending, *0x3382F4 sound on):
// the pitch +0x1C clamped to 500..100000 goes to channel +0x54 (func_2D9D48 (0x2D9D48)(stream, 4, 1)), the pan +0x18
// to
// +0x60 (func_2D9C98 (0x2D9C98)(stream, 7, 1, pan)), the volume f12 to +0x58 (func_2D9D48(stream, 5, 1)), each when
// the
// channel has a stream +0x48; then func_2E1E70 (0x2E1E70)(channel, 1), +0x28 = +0x18 = 0, +0x1C = 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10BB88, ApplyVoice_10BB88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = arg(ctx, 0);
    const float volume = ctx->f[12];
    if (g.ld32(voice) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(voice + 0x28) == 0 || g.ld32(0x3382F4u) == 0)
    {
        ret(ctx, 0x340000u); // left in v0 by a delay slot
        return;
    }
    ctx->f[12] = g.ldf(voice + 0x1C);
    ctx->f[0] = asFloat(0x47C35000u); // 100000
    ctx->f[1] = 500.0f;
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[12])))
        ctx->f[12] = ctx->f[0];
    else if (setCC(ctx, FPU_C_OLT_S(ctx->f[12], ctx->f[1])))
        ctx->f[12] = ctx->f[1];
    g.stf(g.ld32(voice) + 0x54, ctx->f[12]);
    setReg(ctx, 5, 4);
    if (g.ld32(g.ld32(voice) + 0x48) != 0)
        call(rdram, ctx, runtime, 0x2D9D48u, {g.ld32(g.ld32(voice) + 0x48), 4, 1});
    g.st32(g.ld32(voice) + 0x60, g.ld32(voice + 0x18));
    setReg(ctx, 5, 7);
    if (g.ld32(g.ld32(voice) + 0x48) != 0)
        call(rdram, ctx, runtime, 0x2D9C98u, {g.ld32(g.ld32(voice) + 0x48), 7, 1, g.ld32(voice + 0x18)});
    g.stf(g.ld32(voice) + 0x58, volume);
    ctx->f[12] = volume;
    if (g.ld32(g.ld32(voice) + 0x48) != 0)
        call(rdram, ctx, runtime, 0x2D9D48u, {g.ld32(g.ld32(voice) + 0x48), 5, 1});
    const uint32_t v0 = call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(voice), 1});
    ctx->f[0] = 1.0f;
    g.st32(voice + 0x28, 0);
    g.stf(voice + 0x1C, ctx->f[0]);
    g.st32(voice + 0x18, 0);
    ret(ctx, v0);
}
