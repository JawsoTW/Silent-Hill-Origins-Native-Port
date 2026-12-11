// 0x10F670 OpenSound_10F670(src, name, loop): closes what src played (Close_10FC90 (0x10FC90)); with sound on
// (0x3382F4) and a name, takes a free voice (TakeFreeSlot6F8A68_1D9760 (0x1D9760), kept in +0x54) and finds the sound
// (FindInList6F89E0_1D9638 (0x1D9638); none frees the voice again, ReleaseSlot6F8A68_1D97A8 (0x1D97A8)). The voice
// gets
// the loop flag (+0x4C bit 2, handler key 8), the volume +0x58 = the two levels of the mixer at 0x3382F0 multiplied
// (GetFloat18_10E910 (0x10E910), GetFloat10_10E900 (0x10E900); key 5), +0x90 = 1, +0x94 = 0 and the rate (the sound's
// +0x2C word, unsigned, as a float) in +0x54 (key 4). A 3D sound (its +0x54 bit 2) takes the position src +0x58
// (+0x70,
// key 0) and the ranges 10 (+0x88, key 2) and 25 (+0x8C, key 3); others +0x5C = 0 (key 10). Every change also goes to
// the voice's handler +0x48 when it has one (CallHandlerEntryByRef_2D9C40 (0x2D9C40), CallHandlerEntryFloatRef_2D9D48
// (0x2D9D48), CallHandlerEntry_2D9BE8 (0x2D9BE8)). Then SetSoundSource_2E1EC0 (0x2E1EC0)(voice, sound) and
// SetActiveNow_2E1E70 (0x2E1E70)(voice, 1).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10F670, OpenSound_10F670, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), name = arg(ctx, 1), loop = arg(ctx, 2);
    const Frame frame(ctx, 0x80);
    const uint32_t info = frame.at(0);
    call(rdram, ctx, runtime, 0x10FC90u, {src});
    if (g.ld32(0x3382F4u) == 0 || name == 0)
    {
        ret(ctx, 0x340000u); // the lui of the flag's address, left in v0
        return;
    }
    const uint32_t slot = call(rdram, ctx, runtime, 0x1D9760u);
    g.st32(src + 0x54, slot);
    if (slot == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t sound = call(rdram, ctx, runtime, 0x1D9638u, {name});
    if (sound == 0)
    {
        const uint32_t v0 = call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(src + 0x54)});
        g.st32(src + 0x54, 0);
        ret(ctx, v0);
        return;
    }
    for (uint32_t i = 0; i < 0x1C; i += 4)
        g.st32(info + i, g.ld32(sound + 0x2C + i));
    setReg(ctx, 5, g.ld32(sound + 0x44)); // a1: left by the copy
    call(rdram, ctx, runtime, 0x10E910u, {g.ld32(0x3382F0u)});
    const float level1 = ctx->f[0];
    call(rdram, ctx, runtime, 0x10E900u, {g.ld32(0x3382F0u)});
    const float volume = FPU_MUL_S(level1, ctx->f[0]);
    auto voice = [&]() { return g.ld32(src + 0x54); };
    auto handler = [&]() { return g.ld32(voice() + 0x48); };
    auto toFloat = [&](uint32_t u) {
        // unsigned to float: halve keeping the low bit, convert, double
        if (static_cast<int32_t>(u) >= 0)
            return FPU_CVT_S_W(static_cast<int32_t>(u));
        const float half = FPU_CVT_S_W(static_cast<int32_t>((u >> 1) | (u & 1)));
        return FPU_ADD_S(half, half);
    };
    if (loop != 0)
        g.st32(voice() + 0x4C, g.ld32(voice() + 0x4C) | 4);
    else
        g.st32(voice() + 0x4C, g.ld32(voice() + 0x4C) & 0xFFFFFFFBu);
    setReg(ctx, 7, loop); // a3: set in the branch's delay slot
    if (handler() != 0)
        call(rdram, ctx, runtime, 0x2D9C40u, {handler(), 8, 1, loop});
    g.stf(voice() + 0x58, volume);
    ctx->f[12] = volume;
    if (handler() != 0)
        call(rdram, ctx, runtime, 0x2D9D48u, {handler(), 5, 1});
    g.stf(voice() + 0x90, 1.0f);
    g.st32(voice() + 0x94, 0);
    g.stf(voice() + 0x54, toFloat(g.ld32(info)));
    if (handler() != 0)
    {
        ctx->f[12] = toFloat(g.ld32(info));
        call(rdram, ctx, runtime, 0x2D9D48u, {handler(), 4, 1});
    }
    if ((g.ld32(sound + 0x54) & 2) != 0)
    {
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(voice() + 0x70 + i, g.ld32(src + 0x58 + i));
        // a2 / a3: left by the copy and the delay slot
        setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(src + 0x58 + 4)) << 32 | g.ld32(src + 0x58));
        setReg(ctx, 7, src + 0x58);
        if (handler() != 0)
            call(rdram, ctx, runtime, 0x2D9BE8u, {handler(), 0, 1, src + 0x58});
        ctx->f[12] = 10.0f;
        g.stf(voice() + 0x88, ctx->f[12]);
        if (handler() != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {handler(), 2, 1});
        ctx->f[12] = 25.0f;
        g.stf(voice() + 0x8C, ctx->f[12]);
        if (handler() != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {handler(), 3, 1});
    }
    else
    {
        const uint32_t v = voice();
        g.st32(v + 0x5C, 0);
        if (handler() != 0)
        {
            ctx->f[12] = g.ldf(v + 0x5C);
            call(rdram, ctx, runtime, 0x2D9D48u, {handler(), 0xA, 1});
        }
    }
    call(rdram, ctx, runtime, 0x2E1EC0u, {voice(), sound});
    (static_cast<void>(call(rdram, ctx, runtime, 0x2E1E70u, {voice(), 1})), retVoid(ctx));
}
