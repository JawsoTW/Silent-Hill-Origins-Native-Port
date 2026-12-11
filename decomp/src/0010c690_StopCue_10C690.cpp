// 0x10C690 StopCue_10C690(bank, id, sub): with an id and a sub id, frees every one of the 64 slots at +0xB20
// (0x1C bytes each) holding that pair (cleared, +0x14 = 1) and stops every one of the 64 voices at +0x20 (0x2C bytes)
// playing it. A voice with a sound (+0) is faded out over the time at 0x3382F8 when sound is on (0x3382F4) and the
// time is
// above 0 (+0xC and +0x10 = time, unless +0xC is above 0 already); with no fade time the sound is stopped at once
// (func_2E1E70 (0x2E1E70)(sound, 0), its +0x58 = 0, func_2D9D48 (0x2D9D48)(+0x48, 5, 1, 0) when it has one,
// func_1D97A8 (0x1D97A8)(sound)) and the voice reset. func_10E278 (0x10E278) builds the template record on the stack.
// Returns 1 when anything matched, else 0.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10C690, StopCue_10C690, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bank = arg(ctx, 0), id = arg(ctx, 1), sub = arg(ctx, 2);
    if (id == 0 || sub == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0xE0);
    const uint32_t key = frame.at(0), voiceKey = frame.at(0x20);
    uint32_t found = 0;
    call(rdram, ctx, runtime, 0x10E278u, {key});
    const float one = 1.0f, zero = 0.0f;
    ctx->f[0] = one;
    g.st32(key + 0, id);
    g.st32(key + 4, sub);
    g.st32(voiceKey + 4, id);
    g.st32(voiceKey + 8, sub);
    g.stf(key + 0x14, one);
    g.st32(voiceKey + 0, 0);
    g.st32(voiceKey + 0xC, 0);
    g.st32(voiceKey + 0x10, 0);
    g.stf(voiceKey + 0x14, one);
    g.st32(voiceKey + 0x18, 0);
    g.stf(voiceKey + 0x1C, one);
    g.st32(voiceKey + 0x20, 0);
    g.st32(voiceKey + 0x28, 0);
    g.st32(voiceKey + 0x24, 0);
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t slot = bank + 0xB20 + 0x1C * i;
        if (g.ld32(slot + 0) == g.ld32(key + 0) && g.ld32(slot + 4) == g.ld32(key + 4))
        {
            g.st32(slot + 0, 0);
            found = 1;
            g.st32(slot + 4, 0);
            g.st32(slot + 0x10, 0);
            g.st32(slot + 0xC, 0);
            g.st32(slot + 8, 0);
            g.stf(slot + 0x14, one);
        }
        const uint32_t voice = bank + 0x20 + 0x2C * i;
        setReg(ctx, 4, 0x2C); // a0: the record size, set in a branch's delay slot
        const bool match = g.ld32(voice + 4) == g.ld32(voiceKey + 4) && g.ld32(voice + 8) == g.ld32(voiceKey + 8);
        if (!match)
            continue;
        const uint32_t sound = g.ld32(voice + 0);
        setReg(ctx, 4, sound);
        ctx->f[1] = g.ldf(0x3382F8u);
        found = 1;
        if (sound == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[1])))
        {
            ctx->f[0] = g.ldf(voice + 0xC);
            if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], zero)))
            {
                g.stf(voice + 0xC, ctx->f[1]);
                g.stf(voice + 0x10, ctx->f[1]);
            }
            continue;
        }
        setReg(ctx, 6, 1); // a2: left from the match test
        call(rdram, ctx, runtime, 0x2E1E70u, {sound, 0});
        g.stf(g.ld32(voice + 0) + 0x58, zero);
        const uint32_t handler = g.ld32(g.ld32(voice + 0) + 0x48);
        if (handler != 0)
        {
            ctx->f[12] = zero;
            call(rdram, ctx, runtime, 0x2D9D48u, {handler, 5, 1});
        }
        call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(voice + 0)});
        g.stf(voice + 0x20, zero);
        g.st32(voice + 0x24, 0);
        g.st32(voice + 4, 0);
        g.st32(voice + 8, 0);
        g.st32(voice + 0, 0);
        g.stf(voice + 0xC, zero);
        g.stf(voice + 0x10, zero);
        g.stf(voice + 0x14, one);
        g.st32(voice + 0x18, 0);
        g.stf(voice + 0x1C, one);
        g.st32(voice + 0x28, 0);
    }
    ret(ctx, found);
}
