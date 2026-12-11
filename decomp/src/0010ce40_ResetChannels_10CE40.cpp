// 0x10CE40 ResetChannels_10CE40(voices, f12 fade): for each of the 64 channels (+0x20, 0x2C each) the fade
// record (+0xB20, 0x1C each) is cleared (gain 1). A channel with a sound, while sound is on (*0x3382F4), either fades
// (when 0 < fade and its +0xC is at most 0: +0x10 = +0xC = fade, as the game reads the just-cleared +0x10) or is
// stopped: func_2E1E70 (0x2E1E70)(sound, 0), +0x58 = 0, func_2D9D48 (0x2D9D48)(+0x48, 5, 1) and func_1D97A8
// (0x1D97A8),
// then the channel is cleared.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10CE40, ResetChannels_10CE40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voices = arg(ctx, 0);
    const float fade = ctx->f[12];
    uint32_t channel = voices + 0x20, record = voices + 0xB20;
    for (uint32_t i = 0; i < 0x40; ++i, channel += 0x2C, record += 0x1C)
    {
        g.st32(record + 0x0, 0);
        g.st32(record + 0x4, 0);
        g.st32(record + 0x10, 0);
        g.st32(record + 0xC, 0);
        g.st32(record + 0x8, 0);
        g.stf(record + 0x14, 1.0f);
        const uint32_t sound = g.ld32(channel);
        setReg(ctx, 4, sound);
        if (sound == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        const float level = g.ldf(record + 0x10);
        if (setCC(ctx, FPU_C_OLT_S(level, fade)))
        {
            ctx->f[0] = g.ldf(channel + 0xC);
            if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], level)))
            {
                g.stf(channel + 0x10, fade);
                g.stf(channel + 0xC, fade);
            }
            continue;
        }
        call(rdram, ctx, runtime, 0x2E1E70u, {sound, 0});
        g.stf(g.ld32(channel) + 0x58, level);
        const uint32_t node = g.ld32(g.ld32(channel) + 0x48);
        if (node != 0)
        {
            ctx->f[12] = level;
            call(rdram, ctx, runtime, 0x2D9D48u, {node, 5, 1});
        }
        call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(channel)});
        g.stf(channel + 0x20, level);
        g.st32(channel + 0x4, 0);
        g.st32(channel + 0x8, 0);
        g.st32(channel + 0x0, 0);
        g.stf(channel + 0xC, level);
        g.stf(channel + 0x10, level);
        g.stf(channel + 0x14, 1.0f);
        g.st32(channel + 0x18, 0);
        g.stf(channel + 0x1C, 1.0f);
        g.st32(channel + 0x28, 0);
        g.st32(channel + 0x24, 0);
    }
    ret(ctx, 0);
}
