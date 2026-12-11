// 0x10D1D8 UpdateVoices_10D1D8(bank, dt): with sound on (0x3382F4) goes over the 64 slots and voices. A slot
// with a cue (+0xB20 + 0x1C * i) is started (func_10D460 (0x10D460)(bank, cue, sub, slot + 8, its +0x14 / +0x18)) and
// freed. A voice (+0x20 + 0x2C * i) whose sound has ended (its +0x4C bit 2 clear, unless +0x28 keeps it) is stopped:
// func_2E1E70 (0x2E1E70)(sound, 0), +0x58 = 0, func_2D9D48 (0x2D9D48)(+0x48, 5, 1, 0), func_1D97A8 (0x1D97A8)(sound),
// the
// voice reset. A voice fading out (+0xC above 0) loses dt; at 0 or less it is stopped the same way, otherwise its
// sound's
// volume +0x58 becomes the bank level +0x10 * the kind's level (func_10ECA8 (0x10ECA8)(bank, cue +4)) * the voice
// level
// +0x20 * the fade left (+0xC / +0x10), passed on with func_2D9D48 as well.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10D1D8, UpdateVoices_10D1D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bank = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x70);
    if (g.ld32(0x3382F4u) == 0)
    {
        ret(ctx, 0x340000u); // the lui of the flag's address, left in v0
        return;
    }
    const float one = 1.0f, zero = 0.0f;
    auto stopSound = [&](uint32_t voice) {
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(voice + 0), 0});
        g.stf(g.ld32(voice + 0) + 0x58, zero);
        const uint32_t handler = g.ld32(g.ld32(voice + 0) + 0x48);
        setReg(ctx, 5, 5); // a1: set in the branch's delay slot
        if (handler != 0)
        {
            ctx->f[12] = zero;
            call(rdram, ctx, runtime, 0x2D9D48u, {handler, 5, 1});
        }
        call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(voice + 0)});
    };
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t slot = bank + 0xB20 + 0x1C * i;
        setReg(ctx, 4, bank); // a0: set in the branch's delay slot
        if (g.ld32(slot + 0) != 0)
        {
            ctx->f[12] = g.ldf(slot + 0x14);
            ctx->f[13] = g.ldf(slot + 0x18);
            call(rdram, ctx, runtime, 0x10D460u, {bank, g.ld32(slot + 0), g.ld32(slot + 4), slot + 8});
            g.stf(slot + 0x14, one);
            g.st32(slot + 0, 0);
            g.st32(slot + 4, 0);
            g.st32(slot + 0x10, 0);
            g.st32(slot + 0xC, 0);
            g.st32(slot + 8, 0);
        }
        const uint32_t voice = bank + 0x20 + 0x2C * i;
        const uint32_t sound = g.ld32(voice + 0);
        setReg(ctx, 4, sound);
        if (sound == 0)
            continue;
        if (g.ld32(voice + 0x28) == 0 && g.ld32(0x3382F4u) != 0 && (g.ld32(sound + 0x4C) & 2) == 0)
        {
            // the sound has ended
            stopSound(voice);
            g.stf(voice + 0x20, zero);
            g.st32(voice + 4, 0);
            g.st32(voice + 8, 0);
            g.st32(voice + 0, 0);
            g.stf(voice + 0xC, zero);
            g.stf(voice + 0x10, zero);
            g.stf(voice + 0x14, one);
            g.st32(voice + 0x18, 0);
            g.stf(voice + 0x1C, one);
            g.st32(voice + 0x28, 0);
            g.st32(voice + 0x24, 0);
        }
        ctx->f[0] = g.ldf(voice + 0xC);
        if (!setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])))
            continue;
        ctx->f[0] = FPU_SUB_S(ctx->f[0], dt);
        g.stf(voice + 0xC, ctx->f[0]);
        if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], zero)))
        {
            setReg(ctx, 4, g.ld32(voice + 0));
            stopSound(voice);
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
            continue;
        }
        call(rdram, ctx, runtime, 0x10ECA8u, {bank, g.ld32(g.ld32(voice + 4) + 4)});
        const float kindLevel = ctx->f[0];
        const float fade = g.ldf(voice + 0xC), length = g.ldf(voice + 0x10);
        ctx->f[0] = g.ldf(voice + 0x20);
        if (length == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        const float left = FPU_DIV_S(fade, length);
        ctx->f[12] = FPU_MUL_S(FPU_MUL_S(FPU_MUL_S(g.ldf(bank + 0x10), kindLevel), ctx->f[0]), left);
        const uint32_t now = g.ld32(voice + 0);
        if (now == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        g.stf(now + 0x58, ctx->f[12]);
        const uint32_t handler = g.ld32(g.ld32(voice + 0) + 0x48);
        setReg(ctx, 5, 5); // a1: set in the branch's delay slot
        if (handler != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {handler, 5, 1});
    }
    ret(ctx, 0x1C); // the slot size, set in the loop branch's delay slot
}
