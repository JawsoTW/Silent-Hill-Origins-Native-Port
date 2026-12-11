// 0x10CA90 SetCuePitch_10CA90(voice, bank, cue, f12 pitch): with a bank and a cue, a queued request (func_10E278
// (0x10E278) / func_10E880 (0x10E880)) takes the pitch at +0x14; a playing channel (func_10E810 (0x10E810)) gives its
// sound
// (+0) the rate pitch * channel +0x14, kept within 500..100000, at +0x54, sent to func_2D9D48 (0x2D9D48)(+0x48, 4, 1)
// while sound is on (*0x3382F4). Returns 1 when either was found.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10CA90, SetCuePitch_10CA90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = arg(ctx, 0), bank = arg(ctx, 1), cue = arg(ctx, 2);
    const float pitch = ctx->f[12];
    const Frame frame(ctx, 0xB0);
    const uint32_t queued = frame.at(0), request = frame.at(0x20);
    if (bank == 0 || cue == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x10E278u, {queued});
    g.st32(queued + 0x0, bank);
    g.st32(queued + 0x4, cue);
    g.stf(queued + 0x14, 1.0f);
    uint32_t found = 0;
    const uint32_t slot = call(rdram, ctx, runtime, 0x10E880u, {voice, queued});
    if (slot != 0)
    {
        g.stf(slot + 0x14, pitch);
        found = 1;
    }
    g.st32(request + 0x4, bank);
    g.st32(request + 0x8, cue);
    g.st32(request + 0x0, 0);
    g.st32(request + 0xC, 0);
    g.st32(request + 0x10, 0);
    g.stf(request + 0x14, 1.0f);
    g.st32(request + 0x18, 0);
    g.stf(request + 0x1C, 1.0f);
    g.st32(request + 0x20, 0);
    g.st32(request + 0x28, 0);
    g.st32(request + 0x24, 0);
    const uint32_t channel = call(rdram, ctx, runtime, 0x10E810u, {voice, request});
    setReg(ctx, 4, channel);
    if (channel == 0)
    {
        ret(ctx, found);
        return;
    }
    ctx->f[0] = g.ldf(channel + 0x14);
    const uint32_t sound = g.ld32(channel);
    setReg(ctx, 5, sound);
    ctx->f[12] = FPU_MUL_S(pitch, ctx->f[0]);
    if (sound == 0 || g.ld32(0x3382F4u) == 0)
    {
        ret(ctx, 1);
        return;
    }
    ctx->f[0] = 100000.0f;
    ctx->f[1] = 500.0f;
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[12])))
        ctx->f[12] = ctx->f[0];
    else if (setCC(ctx, FPU_C_OLT_S(ctx->f[12], ctx->f[1])))
        ctx->f[12] = ctx->f[1];
    g.stf(sound + 0x54, ctx->f[12]);
    const uint32_t node = g.ld32(g.ld32(channel) + 0x48);
    setReg(ctx, 4, node);
    setReg(ctx, 5, 4); // a1: set in the branch's delay slot
    if (node != 0)
        call(rdram, ctx, runtime, 0x2D9D48u, {node, 4, 1});
    ret(ctx, 1);
}
