// 0x10C3A0 StopBankChannels_10C3A0(voices, bank): each of the 64 channels (+0x20, 0x2C each) of that bank (+8) with
// a cue (+0x24) and a sound (+0), while sound is on (*0x3382F4), either fades (when 0 < the fade *0x3382F8 and its
// +0xC is
// at most 0: +0xC = +0x10 = fade) or is stopped: func_2E1E70 (0x2E1E70)(sound, 0), +0x58 = 0, func_2D9D48
// (0x2D9D48)(+0x48, 5, 1), func_1D97A8 (0x1D97A8), and the channel is cleared.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10C3A0, StopBankChannels_10C3A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voices = arg(ctx, 0), bank = arg(ctx, 1);
    uint32_t channel = voices + 0x20;
    for (uint32_t i = 0; i < 0x40; ++i, channel += 0x2C)
    {
        if (g.ld32(channel + 8) != bank || g.ld32(channel + 0x24) == 0)
            continue;
        const uint32_t sound = g.ld32(channel);
        setReg(ctx, 4, sound);
        ctx->f[1] = g.ldf(0x3382F8u);
        if (sound == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        const float zero = 0.0f;
        if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[1])))
        {
            ctx->f[0] = g.ldf(channel + 0xC);
            if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], zero)))
            {
                g.stf(channel + 0xC, ctx->f[1]);
                g.stf(channel + 0x10, ctx->f[1]);
            }
            continue;
        }
        call(rdram, ctx, runtime, 0x2E1E70u, {sound, 0});
        g.stf(g.ld32(channel) + 0x58, zero);
        const uint32_t node = g.ld32(g.ld32(channel) + 0x48);
        if (node != 0)
        {
            ctx->f[12] = zero;
            call(rdram, ctx, runtime, 0x2D9D48u, {node, 5, 1});
        }
        call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(channel)});
        g.stf(channel + 0x20, zero);
        g.st32(channel + 0x4, 0);
        g.st32(channel + 0x8, 0);
        g.st32(channel + 0x0, 0);
        g.stf(channel + 0xC, zero);
        g.stf(channel + 0x10, zero);
        g.stf(channel + 0x14, 1.0f);
        g.st32(channel + 0x18, 0);
        g.stf(channel + 0x1C, 1.0f);
        g.st32(channel + 0x28, 0);
        g.st32(channel + 0x24, 0);
    }
    ret(ctx, 0);
}
