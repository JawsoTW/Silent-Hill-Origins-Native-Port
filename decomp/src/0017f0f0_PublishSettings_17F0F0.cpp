// 0x17F0F0 PublishSettings_17F0F0(): copies the game's settings into the shared variable group: in the group
// (FindOrCreate_6B4144) under the name 0x3389A8, each named variable (FindOrAddByName, created when missing) gets
//  - the four floats of the sound bank 0x3382F0 (GetFloat10 / 14 / 18 / 1C) under the names at 0x3389AC..0x3389B8,
//  - the word 0x3389A0 (mode 2) under 0x3389BC, the words 0x338974 and 0x338980..0x33899C (mode 1) under
//    0x3389C0..0x3389E0, and the word 0x3389A4 (mode 2) under 0x3389E4.
// Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F0F0, PublishSettings_17F0F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t groupName = 0x3389A8u, bank = 0x3382F0u;
    // the named variable in the settings group, or 0
    const auto variable = [&](uint32_t group) {
        if (group == 0)
            return 0u;
        return call(rdram, ctx, runtime, 0x1F4F58u, {group, g.ld32(groupName), 1}); // FindOrAddByName
    };
    const uint32_t floatGetters[4] = {0x10E900u, 0x10E908u, 0x10E910u, 0x10E918u}; // GetFloat10 / 14 / 18 / 1C
    for (uint32_t k = 0; k < 4; ++k)
    {
        call(rdram, ctx, runtime, floatGetters[k], {g.ld32(bank)});
        const float value = ctx->f[0];
        const uint32_t name = g.ld32(0x3389ACu + 4 * k);
        const uint32_t var = variable(call(rdram, ctx, runtime, 0x1F48D0u, {})); // FindOrCreate_6B4144
        if (var != 0)
        {
            ctx->f[12] = value;
            call(rdram, ctx, runtime, 0x1F4C30u, {var, name}); // Call1F5080Mode5Float
        }
    }
    struct Word
    {
        uint32_t value, name, setter;
    };
    static constexpr Word words[] = {
        {0x3389A0u, 0x3389BCu, 0x1F4BE0u}, // Call1F5080Mode2Ref
        {0x338974u, 0x3389C0u, 0x1F4BB8u}, // Call1F5080Mode1Ref from here
        {0x338980u, 0x3389C4u, 0x1F4BB8u},
        {0x338984u, 0x3389C8u, 0x1F4BB8u},
        {0x338988u, 0x3389CCu, 0x1F4BB8u},
        {0x33898Cu, 0x3389D0u, 0x1F4BB8u},
        {0x338990u, 0x3389D4u, 0x1F4BB8u},
        {0x338994u, 0x3389D8u, 0x1F4BB8u},
        {0x338998u, 0x3389DCu, 0x1F4BB8u},
        {0x33899Cu, 0x3389E0u, 0x1F4BB8u},
        {0x3389A4u, 0x3389E4u, 0x1F4BE0u},
    };
    for (const Word &w : words)
    {
        const uint32_t value = g.ld32(w.value), name = g.ld32(w.name);
        const uint32_t var = variable(call(rdram, ctx, runtime, 0x1F48D0u, {})); // FindOrCreate_6B4144
        if (var != 0)
            call(rdram, ctx, runtime, w.setter, {var, name, value});
    }
    ret(ctx, 1);
}
