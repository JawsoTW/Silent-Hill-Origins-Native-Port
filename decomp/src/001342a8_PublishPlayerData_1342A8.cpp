// 0x1342A8 PublishPlayerData_1342A8(player): writes the player's state into the "PlayerData" script variables. Each
// value i goes through its name (GetTable68EA90_139120 (0x139120)(i)), the variable set (FindOrCreate_6B4144_1F48D0
// (0x1F48D0)) and the "PlayerData" entry (FindOrAddByName_1F4F58 (0x1F4F58), create 1; the string at 0x68DC80, or
// 0x68D530 for the two vectors), skipped when either is missing: 1 / 2 the pair from GetPairF70_126E90 (0x126E90)
// (Call1F5080Mode7_1F4C58 (0x1F4C58)), 3 the health ratio +0xBDC / +0xBD8 held at 1 (0 or less: 1) and 4 +0xBD8
// (Call1F5080Mode5Float_1F4C30 (0x1F4C30)), 11 / 12 the position and facing (GetPart40Vec40_13C308 (0x13C308),
// GetPart40Vec30_13C3D0 (0x13C3D0); Call1F5080Mode8_1F4CA8 (0x1F4CA8), 12 bytes), 13 +0x1B84
// (Call1F5080Mode2Ref_1F4BE0
// (0x1F4BE0)), 14 +0x1B8C (Call1F5080Mode1Ref_1F4BB8 (0x1F4BB8)); then when dead (+0xBDC <= 0) 6 and 7 = 1, else 6
// +0x1988, 7 +0x1524 and the floats 9 +0x1ABC, 8 +0x1ACC, 10 +0x1AB4.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1342A8, PublishPlayerData_1342A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t position = frame.at(0), facing = frame.at(0x10), pairA = frame.at(0x20), pairB = frame.at(0x24);
    const uint32_t kPlayerData = 0x68DC80u, kPlayerDataVec = 0x68D530u; // both "PlayerData"
    g.st32(pairA, 0);
    g.st32(pairB, 0);
    call(rdram, ctx, runtime, 0x126E90u, {player, pairA, pairB});
    // the entry for value i, 0 when the set or the entry is missing; name gets the value's name
    uint32_t name = 0;
    auto entry = [&](uint32_t i, uint32_t category) {
        name = call(rdram, ctx, runtime, 0x139120u, {i});
        const uint32_t set = call(rdram, ctx, runtime, 0x1F48D0u);
        if (set == 0)
            return 0u;
        return call(rdram, ctx, runtime, 0x1F4F58u, {set, category, 1});
    };
    // a word value (setter Mode7 / Mode2Ref / Mode1Ref) and a float one (Mode5Float)
    auto putWord = [&](uint32_t i, uint32_t setter, uint32_t value) {
        if (const uint32_t e = entry(i, kPlayerData))
            call(rdram, ctx, runtime, setter, {e, name, value});
    };
    auto putFloat = [&](uint32_t i, float value) {
        if (const uint32_t e = entry(i, kPlayerData))
        {
            ctx->f[12] = value;
            call(rdram, ctx, runtime, 0x1F4C30u, {e, name});
        }
    };
    putWord(1, 0x1F4C58u, g.ld32(pairA));
    putWord(2, 0x1F4C58u, g.ld32(pairB));
    // the health ratio, at most 1
    float ratio = 1.0f;
    const float health = g.ldf(player + 0xBDC);
    if (setCC(ctx, FPU_C_LT_S(0.0f, health)))
    {
        const float most = g.ldf(player + 0xBD8);
        if (most == 0.0f)
            ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
        ratio = FPU_DIV_S(health, most);
        if (setCC(ctx, FPU_C_LT_S(1.0f, ratio)))
            ratio = 1.0f;
    }
    putFloat(3, ratio);
    putFloat(4, g.ldf(player + 0xBD8));
    call(rdram, ctx, runtime, 0x13C308u, {player, position});
    if (const uint32_t e = entry(0xB, kPlayerDataVec))
        call(rdram, ctx, runtime, 0x1F4CA8u, {e, name, position, 0xC});
    call(rdram, ctx, runtime, 0x13C3D0u, {player, facing});
    if (const uint32_t e = entry(0xC, kPlayerDataVec))
        call(rdram, ctx, runtime, 0x1F4CA8u, {e, name, facing, 0xC});
    putWord(0xD, 0x1F4BE0u, g.ld32(player + 0x1B84));
    putWord(0xE, 0x1F4BB8u, g.ld32(player + 0x1B8C));
    if (setCC(ctx, FPU_C_LE_S(g.ldf(player + 0xBDC), 0.0f))) // dead
    {
        putWord(6, 0x1F4BB8u, 1);
        putWord(7, 0x1F4BB8u, 1);
    }
    else
    {
        putWord(6, 0x1F4BB8u, g.ld32(player + 0x1988));
        putWord(7, 0x1F4BB8u, g.ld32(player + 0x1524));
        putFloat(9, g.ldf(player + 0x1ABC));
        putFloat(8, g.ldf(player + 0x1ACC));
        putFloat(0xA, g.ldf(player + 0x1AB4));
    }
    retVoid(ctx);
}
