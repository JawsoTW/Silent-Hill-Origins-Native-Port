// 0x10D460 PlaySound_10D460(player, def, owner, pos, f12 = pitch, f13 = volume): starts sound def for owner at
// pos on the sound player. Needs all three, the player's +0xC and the sound system (0x3382F4); returns 0 without
// them.
// Takes the first of the player's 64 voices (+0x20, 0x2C bytes) with no def, no owner and +0xC = 0.0 and a free
// channel
// (TakeFreeSlot6F8A68_1D9760 (0x1D9760), voice +0) and records def / owner in it; picks one of def's +0x30 samples at
// random (rand_316030 (0x316030); FindInList6F89E0_1D9638 (0x1D9638)), and without one gives the channel back
// (ReleaseSlot6F8A68_1D97A8 (0x1D97A8)) and clears the voice. Otherwise: voice +0x14 = the sample rate times def
// +0x14,
// +0x20 = volume, +0x24 = def +0x20 (the channel's loop flag 4); the channel gets the volume player +0x10 * the
// kind's
// gain (GetFloatByKind_10ECA8 (0x10ECA8)) * volume, def +8 / +0xC, the rate * pitch held to 500..100000, and either
// the
// 3D position with def's min / max distances (+0x18 / +0x1C, when above 0) or def's pan +0x2C; each also goes to the
// channel's handler +0x48 when it has one (CallHandlerEntryByRef_2D9C40 (0x2D9C40), CallHandlerEntryFloatRef_2D9D48
// (0x2D9D48), CallHandlerEntry_2D9BE8 (0x2D9BE8)). Then SetSoundSource_2E1EC0 (0x2E1EC0), SetActiveNow_2E1E70
// (0x2E1E70)(channel, 1); returns 1.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10D460, PlaySound_10D460, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0), def = arg(ctx, 1), owner = arg(ctx, 2), pos = arg(ctx, 3);
    const float pitch = ctx->f[12], volume = ctx->f[13];
    const Frame frame(ctx, 0xB0);
    const uint32_t blank = frame.at(0), sample = frame.at(0);
    if (def == 0 || owner == 0 || pos == 0 || g.ld32(player + 0xC) == 0 || g.ld32(0x3382F4u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    // a blank voice on the stack (only its +8 is compared with)
    ctx->f[0] = 1.0f;
    for (uint32_t o = 0; o < 0x2C; o += 4)
        g.st32(blank + o, 0);
    g.stf(blank + 0x14, 1.0f);
    g.stf(blank + 0x1C, 1.0f);
    uint32_t voice = 0;
    for (uint32_t k = 0; k < 64; ++k)
    {
        const uint32_t v = player + 0x20 + 0x2C * k;
        if (g.ld32(v + 4) != 0 || g.ld32(v + 8) != g.ld32(blank + 8))
            continue;
        ctx->f[0] = g.ldf(v + 0xC);
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[0], 0.0f)))
        {
            voice = v;
            setReg(ctx, 4, 1); // the search's registers, as the original leaves them
            setReg(ctx, 5, v);
            setReg(ctx, 6, 0x2C * k);
            setReg(ctx, 7, k + 1);
            setReg(ctx, 8, frame.at(0));
            setReg(ctx, 9, 1);
            setReg(ctx, 10, 0);
            break;
        }
    }
    if (voice == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t channel = call(rdram, ctx, runtime, 0x1D9760u);
    g.st32(voice + 0x0, channel);
    if (channel == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(voice + 0x8, owner);
    g.st32(voice + 0x4, def);
    const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u));
    const int32_t samples = static_cast<int32_t>(g.ld32(def + 0x30));
    const int32_t pick = static_cast<int32_t>(static_cast<int64_t>(r) % samples);
    const uint32_t pickAt = g.ld32(def + 0x34) + 4 * static_cast<uint32_t>(pick);
    setReg(ctx, 5, pickAt); // a1: left
    const uint32_t source = call(rdram, ctx, runtime, 0x1D9638u, {g.ld32(pickAt)});
    if (source == 0)
    {
        call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(voice + 0x0)});
        ctx->f[0] = 1.0f;
        for (uint32_t o = 0; o < 0x2C; o += 4)
            g.st32(voice + o, 0);
        g.stf(voice + 0x1C, 1.0f);
        g.stf(voice + 0x14, 1.0f);
        ret(ctx, 0);
        return;
    }
    for (uint32_t o = 0; o < 0x1C; o += 4)
        g.st32(sample + o, g.ld32(source + 0x2C + o));
    // the sample rate (unsigned) as a float
    const uint32_t rate = g.ld32(sample + 0);
    float rateF;
    if (static_cast<int32_t>(rate) < 0)
    {
        const float half = FPU_CVT_S_W((rate >> 1) | (rate & 1));
        rateF = FPU_ADD_S(half, half);
    }
    else
    {
        rateF = FPU_CVT_S_W(rate);
    }
    g.stf(voice + 0x14, FPU_MUL_S(rateF, g.ldf(def + 0x14)));
    g.stf(voice + 0x20, volume);
    g.st32(voice + 0x24, g.ld32(def + 0x20));
    const uint32_t ch = g.ld32(voice + 0x0);
    if (g.ld32(def + 0x20) != 0)
        g.st32(ch + 0x4C, g.ld32(ch + 0x4C) | 4);
    else
        g.st32(ch + 0x4C, g.ld32(ch + 0x4C) & 0xFFFFFFFBu);
    // tells the channel's handler (when it has one) setting `what`
    auto handler = [&]() { return g.ld32(g.ld32(voice + 0x0) + 0x48); };
    auto tellFloat = [&](uint32_t what, float value) {
        setReg(ctx, 5, what);
        if (const uint32_t h = handler())
        {
            ctx->f[12] = value;
            call(rdram, ctx, runtime, 0x2D9D48u, {h, what, 1});
        }
    };
    setReg(ctx, 5, 8);
    if (const uint32_t h = handler())
        call(rdram, ctx, runtime, 0x2D9C40u, {h, 8, 1, g.ld32(def + 0x20)});
    call(rdram, ctx, runtime, 0x10ECA8u, {player, g.ld32(def + 4)});
    const float gain = ctx->f[0];
    const float loud = FPU_MUL_S(FPU_MUL_S(g.ldf(player + 0x10), gain), volume);
    g.stf(g.ld32(voice + 0x0) + 0x58, loud);
    tellFloat(5, loud);
    g.stf(g.ld32(voice + 0x0) + 0x90, g.ldf(def + 0x8));
    g.stf(g.ld32(voice + 0x0) + 0x94, g.ldf(def + 0xC));
    float speed = FPU_MUL_S(g.ldf(voice + 0x14), pitch);
    const float kFastest = asFloat(0x47C35000u), kSlowest = 500.0f;
    if (setCC(ctx, FPU_C_LT_S(kFastest, speed)))
        speed = kFastest;
    else if (setCC(ctx, FPU_C_LT_S(speed, kSlowest)))
        speed = kSlowest;
    ctx->f[12] = speed; // f12 holds it from here on in the original
    g.stf(g.ld32(voice + 0x0) + 0x54, speed);
    tellFloat(4, speed);
    if (g.ld32(source + 0x54) & 2) // 3D
    {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(g.ld32(voice + 0x0) + 0x70 + o, g.ld32(pos + o));
        setReg64(ctx, 6, g.ld64(pos)); // a2 / a3: left
        setReg(ctx, 7, pos);
        if (const uint32_t h = handler())
            call(rdram, ctx, runtime, 0x2D9BE8u, {h, 0, 1, pos});
        const float nearest = FPU_CVT_S_W(g.ld32(def + 0x18));
        if (setCC(ctx, FPU_C_LT_S(0.0f, nearest)))
        {
            g.stf(g.ld32(voice + 0x0) + 0x88, nearest);
            tellFloat(2, FPU_CVT_S_W(g.ld32(def + 0x18)));
        }
        const float farthest = FPU_CVT_S_W(g.ld32(def + 0x1C));
        if (setCC(ctx, FPU_C_LT_S(0.0f, farthest)))
        {
            g.stf(g.ld32(voice + 0x0) + 0x8C, farthest);
            tellFloat(3, FPU_CVT_S_W(g.ld32(def + 0x1C)));
        }
    }
    else
    {
        g.stf(g.ld32(voice + 0x0) + 0x5C, g.ldf(def + 0x2C));
        tellFloat(0xA, g.ldf(def + 0x2C));
    }
    call(rdram, ctx, runtime, 0x2E1EC0u, {g.ld32(voice + 0x0), source});
    call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(voice + 0x0), 1});
    ret(ctx, 1);
}
