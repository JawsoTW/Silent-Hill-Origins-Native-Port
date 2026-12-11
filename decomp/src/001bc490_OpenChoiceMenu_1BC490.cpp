// 0x1BC490 OpenChoiceMenu_1BC490(menu, player, labels, owner): first releases the current entry at *0x6B43B8
// (0x1FF460) when it is not the one at *0x701A70 and is in use. Marks the four choice states +0x1C..+0x28 as 6
// (hidden), clears and then copies the five label words to +0x8. With no label at all it returns 0. Otherwise it
// looks up +0x5C (0x18F650, when the third label is set), +0x60 (0x191148 when the fourth label is set and the
// player's +0x54 is 14, else whether the player is the one at *0x338B2C + 0x6C) and +0x64 (the player's +0x68,
// when the fifth label is set), stores the owner at +0x38, sets +0x0 = 1 and +0x2C = 0, and sets +0x4 when the
// check at *0x7310B0 fails and both 0x338474 and 0x338478 are 0. The states of the shown choices are then the
// numbers of the labels that are set (count at +0x30), +0x68 gets the owner's text window (0x216EA0), +0x3C..+0x58
// get the eight strings from 0x3392F8 (0x1F3648), +0x34 gets 0x1BE5A0's width, and it returns 1.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BC490, OpenChoiceMenu_1BC490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), player = arg(ctx, 1), labels = arg(ctx, 2), owner = arg(ctx, 3);
    Frame f(ctx, 0x70);
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t slots[5] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t current = g.ld32(0x6B43B8u);
    setReg(ctx, 8, current); // t0 keeps the entry
    if (current != g.ld32(0x701A70u) && g.ld32(current) != 0)
    {
        const uint32_t handle = f.at(0);
        g.st32(handle, current);
        g.st32(handle + 4u, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {handle});
    }
    g.st32(menu + 0x1Cu, 6);
    g.st32(menu + 0x28u, 6);
    g.st32(menu + 0x24u, 6);
    g.st32(menu + 0x20u, 6);
    const uint32_t shown = menu + 0x8u;
    call(rdram, ctx, runtime, 0x3124F4u, {shown, 0, 0x14u});
    for (uint32_t k = 0; k < 5; ++k)
        g.st32(shown + k * 4u, g.ld32(labels + k * 4u));
    setReg(ctx, 6, labels + 0x14u); // a2 keeps the copy loop's source pointer
    const uint32_t third = g.ld32(menu + 0x10u);
    if (g.ld32(menu + 0x8u) == 0 && g.ld32(menu + 0xCu) == 0 && third == 0 && g.ld32(menu + 0x14u) == 0 &&
        g.ld32(menu + 0x18u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (third != 0)
        g.st32(menu + 0x5Cu, call(rdram, ctx, runtime, 0x18F650u, {g.ld32(0x338B2Cu), player}));
    if (g.ld32(menu + 0x14u) != 0)
    {
        if (g.ld32(player + 0x54u) == 0xEu)
            g.st32(menu + 0x60u, call(rdram, ctx, runtime, 0x191148u, {g.ld32(0x338B2Cu), player}));
        else
            g.st32(menu + 0x60u, g.ld32(g.ld32(0x338B2Cu) + 0x6Cu) == player ? 1u : 0u);
    }
    if (g.ld32(menu + 0x18u) != 0)
        g.st32(menu + 0x64u, g.ld32(player + 0x68u));
    g.st32(menu + 0x38u, owner);
    g.st32(menu + 0x0u, 1);
    g.st32(menu + 0x2Cu, 0);
    if (call(rdram, ctx, runtime, g.ld32(0x7310B0u), {player, g.ld32(0x33932Cu)}) != 0)
        g.st32(menu + 0x4u, 0);
    else
        g.st32(menu + 0x4u, g.ld32(0x338474u) == 0 && g.ld32(0x338478u) == 0 ? 1u : 0u);
    uint32_t count = 0;
    for (uint32_t i = 0; i < 5; ++i)
        if (g.ld32(shown + i * 4u) != 0)
            g.st32(menu + 0x1Cu + 4u * count++, i);
    g.st32(menu + 0x30u, count);
    setReg(ctx, 5, 5); // a1 / a2 keep the loop's counters
    setReg(ctx, 6, count);
    g.st32(menu + 0x68u, call(rdram, ctx, runtime, 0x216EA0u, {g.ld32(g.ld32(g.ld32(menu + 0x38u) + 0x44u) + 0x144u)}));
    for (uint32_t k = 0; k < 8; ++k)
        g.st32(menu + 0x3Cu + k * 4u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x3392F8u + k * 4u), 0}));
    call(rdram, ctx, runtime, 0x1BE5A0u, {menu});
    g.stf(menu + 0x34u, ctx->f[0]);
    ret(ctx, 1);
}
