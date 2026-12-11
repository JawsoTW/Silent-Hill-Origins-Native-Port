// 0x10E570 StartVoice_10E570(voice, bank, cue, f12 volume): with no bank or cue it does nothing (0).
// A request (bank, cue, pitch 1, gain 1) is looked up with func_10E810 (0x10E810); a playing channel takes the volume
// (+0x20), and its sound (+0) gets voice +0x10 * func_10ECA8 (0x10ECA8)(voice, bank->+4) * volume at +0x58 and sent
// to
// func_2D9D48 (0x2D9D48)(+0x48, 5, 1) when sound is on (*0x3382F4). With no channel, func_10E278 (0x10E278) clears
// the
// request and func_10E880 (0x10E880) queues it; a queued slot takes the volume at +0x18. Returns 1 once started or
// queued.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10E570, StartVoice_10E570, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = arg(ctx, 0), bank = arg(ctx, 1), cue = arg(ctx, 2);
    const float volume = ctx->f[12];
    const Frame frame(ctx, 0xA0);
    const uint32_t request = frame.at(0);
    if (bank == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (cue == 0)
    {
        setReg(ctx, 5, request); // a1: set in the branch's delay slot
        ret(ctx, 0);
        return;
    }
    g.st32(request + 0x0, 0);
    g.st32(request + 0x4, bank);
    g.st32(request + 0x8, cue);
    g.st32(request + 0xC, 0);
    g.st32(request + 0x10, 0);
    g.stf(request + 0x14, 1.0f);
    g.st32(request + 0x18, 0);
    g.stf(request + 0x1C, 1.0f);
    g.st32(request + 0x20, 0);
    g.st32(request + 0x28, 0);
    g.st32(request + 0x24, 0);
    const uint32_t channel = call(rdram, ctx, runtime, 0x10E810u, {voice, request});
    if (channel == 0)
    {
        call(rdram, ctx, runtime, 0x10E278u, {request});
        g.st32(request + 0x0, bank);
        g.st32(request + 0x4, cue);
        g.stf(request + 0x14, 1.0f);
        const uint32_t queued = call(rdram, ctx, runtime, 0x10E880u, {voice, request});
        if (queued == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.stf(queued + 0x18, volume);
        ret(ctx, 1);
        return;
    }
    g.stf(channel + 0x20, volume);
    call(rdram, ctx, runtime, 0x10ECA8u, {voice, g.ld32(bank + 4)});
    ctx->f[1] = FPU_MUL_S(g.ldf(voice + 0x10), ctx->f[0]);
    const uint32_t sound = g.ld32(channel);
    setReg(ctx, 4, sound);
    ctx->f[12] = FPU_MUL_S(ctx->f[1], volume);
    if (sound == 0 || g.ld32(0x3382F4u) == 0)
    {
        ret(ctx, 1);
        return;
    }
    g.stf(sound + 0x58, ctx->f[12]);
    const uint32_t node = g.ld32(g.ld32(channel) + 0x48);
    if (node != 0)
        call(rdram, ctx, runtime, 0x2D9D48u, {node, 5, 1});
    else
    {
        setReg(ctx, 4, 0);
        setReg(ctx, 5, 5); // a1: set in the branch's delay slot
    }
    ret(ctx, 1);
}
