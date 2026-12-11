// 0x17EAE0 LoadSettings_17EAE0(): reads the game's settings back from the shared variable group (the reverse of
// PublishSettings_17F0F0). Each value starts as its current setting in a stack slot; when the group (FindOrCreate_6B4144,
// then FindOrAddByName(.., 0x3389A8's name, 0) without creating it) is there, the named variable overwrites the slot
// (Call1F5340Kind5 for floats, Kind2 / Kind1 for words). Then:
//  - the sound bank 0x3382F0 gets its four floats back (0x10E920 / 0x10EA00 / 0x10EAE0 / 0x10EBC8, value in f12),
//  - 0x3389A0 (Kind2, then Nothing_1E48E0), 0x338974, 0x338980 (then Update1E48D8 of 0x33870C -> +0xC when set),
//    0x338984..0x338990, 0x338994 (then SetGlobalFloat338618(Global33861C, 5.0 when set else 1.0)), 0x338998
//    (then SetGlobal33E700_1E48F8), 0x33899C (then SetGlobal338614_158818(Global33861C, it)) and 0x3389A4 (Kind2;
//    1..4 picks the resource named at 0x338960 + 4 * it, whose first word goes to SetGlobal338484, else 0).
// Returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x17EAE0, LoadSettings_17EAE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t bank = 0x3382F0u, groupName = 0x3389A8u;
    // reads the named variable into `slot` with `getter` when the group has it
    const auto read = [&](uint32_t nameAt, uint32_t getter, uint32_t slot) {
        const uint32_t group = g.ld32(groupName), name = g.ld32(nameAt);
        const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u); // FindOrCreate_6B4144
        if (root == 0)
            return;
        const uint32_t var = call(rdram, ctx, runtime, 0x1F4F58u, {root, group, 0}); // FindOrAddByName
        if (var != 0)
            call(rdram, ctx, runtime, getter, {var, name, slot});
    };
    // a word setting: its slot starts as the setting, is read back and stored
    const auto word = [&](uint32_t setting, uint32_t nameAt, uint32_t getter, uint32_t slot) {
        g.st32(slot, g.ld32(setting));
        read(nameAt, getter, slot);
        g.st32(setting, g.ld32(slot));
        return g.ld32(slot);
    };
    constexpr uint32_t kFloat = 0x1F4DA0u, kWord2 = 0x1F4D48u, kWord1 = 0x1F4D20u; // Call1F5340Kind5 / Kind2 / Kind1

    const uint32_t floatGetters[4] = {0x10E900u, 0x10E908u, 0x10E910u, 0x10E918u}; // GetFloat10 / 14 / 18 / 1C
    for (uint32_t k = 0; k < 4; ++k)
    {
        call(rdram, ctx, runtime, floatGetters[k], {g.ld32(bank)});
        g.stf(frame.at(4 * k), ctx->f[0]);
    }
    for (uint32_t k = 0; k < 4; ++k)
        read(0x3389ACu + 4 * k, kFloat, frame.at(4 * k));
    const uint32_t floatSetters[4] = {0x10E920u, 0x10EA00u, 0x10EAE0u, 0x10EBC8u};
    for (uint32_t k = 0; k < 4; ++k)
    {
        ctx->f[12] = g.ldf(frame.at(4 * k));
        call(rdram, ctx, runtime, floatSetters[k], {g.ld32(bank)});
    }

    call(rdram, ctx, runtime, 0x1E48E0u, {word(0x3389A0u, 0x3389BCu, kWord2, frame.at(0x10))}); // Nothing_1E48E0
    word(0x338974u, 0x3389C0u, kWord1, frame.at(0x14));
    word(0x338980u, 0x3389C4u, kWord1, frame.at(0x18));
    if (const uint32_t world = g.ld32(g.ld32(0x33870Cu) + 0xC); world != 0)
        call(rdram, ctx, runtime, 0x178A00u, {world}); // Update1E48D8
    word(0x338984u, 0x3389C8u, kWord1, frame.at(0x1C));
    word(0x338988u, 0x3389CCu, kWord1, frame.at(0x20));
    word(0x33898Cu, 0x3389D0u, kWord1, frame.at(0x24));
    word(0x338990u, 0x3389D4u, kWord1, frame.at(0x28));
    word(0x338994u, 0x3389D8u, kWord1, frame.at(0x2C));
    {
        const uint32_t target = call(rdram, ctx, runtime, 0x1586D8u); // Global33861C_1586D8
        ctx->f[12] = g.ld32(0x338994u) != 0 ? fbits(0x40A00000u) : fbits(0x3F800000u);
        call(rdram, ctx, runtime, 0x158808u, {target}); // SetGlobalFloat338618
    }
    call(rdram, ctx, runtime, 0x1E48F8u, {word(0x338998u, 0x3389DCu, kWord1, frame.at(0x30))}); // SetGlobal33E700_1E48F8
    word(0x33899Cu, 0x3389E0u, kWord1, frame.at(0x34));
    {
        const uint32_t target = call(rdram, ctx, runtime, 0x1586D8u); // Global33861C_1586D8
        call(rdram, ctx, runtime, 0x158818u, {target, g.ld32(0x33899Cu)}); // SetGlobal338614_158818
    }
    // PS2RECOMP-QUIRK: blez tests the low 32 bits.
    const int32_t pick = int32_t(word(0x3389A4u, 0x3389E4u, kWord2, frame.at(0x38)));
    uint32_t chosen = 0;
    if (pick > 0 && pick < 5)
        if (const uint32_t resource = call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(0x338960u + 4 * uint32_t(pick))}); resource != 0)
            chosen = g.ld32(resource); // FindResource_1B44D0
    call(rdram, ctx, runtime, 0x146A78u, {chosen}); // SetGlobal338484
    ret(ctx, 1);
}
