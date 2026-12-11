// 0x1B0540 HandleMenuInput_1B0540(menu, input, allowed): does nothing while +0x248 is set (returns it). While
// 0x180F90() reports the menu screen up: state +0x150 0x1B with input 8 closes it (0x1B07B8(menu)), state 3 with
// +0x244 set passes the input on, and states other than 0, 9 and 0xA return at once (v0 = state ^ 0xA). Then any
// state but 0x1B passes the input to 0x1B2798(menu, input). In state 0x1B: with +0x240 set only
// input 8 closes; otherwise, when allowed and 0x17B158(*0x33870C) is 0, input 8 closes unless the player's
// (0x1D8030() +0x14) 0x137BD0 check passes, input 9 uses the player's item (0x137B30 / 0x137CC8, then 0x1B0930(menu,
// 1, 0, 1, 1)) and plays sound *0x6B43B8 (else *0x6B43C0) through 0x1FF460 unless it is the current one *0x701A70
// or empty, and input 1 (when the check fails) plays *0x6BF050 the same way, sets +0x158 = +0x164, calls
// 0x1AFA18(menu, 0, 1) and enters state 2.
// plays sound if it is set and not the current one; returns v0 as the original leaves it
// the player's check: 0 when the player has no +0x14 item
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B0540, HandleMenuInput_1B0540, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), input = arg(ctx, 1), allowed = arg(ctx, 2);
    Frame f(ctx, 0x50);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0x40u, 0x30u, 0x20u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    if (g.ld32(menu + 0x248u) != 0)
    {
        ret(ctx, g.ld32(menu + 0x248u));
        return;
    }
    auto closeMenu = [&]()
    {
        call(rdram, ctx, runtime, 0x1B07B8u, {menu});
        retVoid(ctx);
    };
    auto passOn = [&]()
    {
        call(rdram, ctx, runtime, 0x1B2798u, {menu, input});
        retVoid(ctx);
    };
    auto playSound = [&](uint32_t sound) -> bool
    {
        if (sound == g.ld32(0x701A70u))
            return false;
        if (g.ld32(sound) == 0)
            return false;
        g.st32(f.at(0), sound);
        g.st32(f.at(4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
        return true;
    };
    auto playerCheck = [&]() -> uint32_t
    {
        const uint32_t item = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0x14u);
        return item != 0 ? call(rdram, ctx, runtime, 0x137BD0u, {item}) : 0u;
    };
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
    {
        const uint32_t state = g.ld32(menu + 0x150u);
        if (state == 0x1Bu && g.ld32(input) == 8u)
        {
            closeMenu();
            return;
        }
        if (state == 3u && g.ld32(menu + 0x244u) != 0)
        {
            passOn();
            return;
        }
        if (state != 0 && state != 9u && state != 0xAu)
        {
            ret(ctx, state ^ 0xAu);
            return;
        }
    }
    if (g.ld32(menu + 0x150u) != 0x1Bu)
    {
        passOn();
        return;
    }
    if (g.ld32(menu + 0x240u) != 0)
    {
        if (g.ld32(input) != 8u)
        {
            ret(ctx, 8);
            return;
        }
        closeMenu();
        return;
    }
    if (allowed == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    const uint32_t busy = call(rdram, ctx, runtime, 0x17B158u, {g.ld32(0x33870Cu)});
    if (busy != 0)
    {
        ret(ctx, busy);
        return;
    }
    call(rdram, ctx, runtime, 0x1D8030u, {});
    const int32_t key = static_cast<int32_t>(g.ld32(input));
    if (key == 8)
    {
        const uint32_t ok = playerCheck();
        if (ok != 0)
        {
            ret(ctx, ok);
            return;
        }
        closeMenu();
        return;
    }
    if (key >= 9)
    {
        if (key != 9)
        {
            ret(ctx, 9);
            return;
        }
        const uint32_t item = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0x14u);
        uint32_t sound = g.ld32(0x6B43C0u);
        if (item != 0 && call(rdram, ctx, runtime, 0x137B30u, {item}) != 0)
        {
            call(rdram, ctx, runtime, 0x137CC8u, {item});
            call(rdram, ctx, runtime, 0x1B0930u, {menu, 1, 0, 1, 1});
            sound = g.ld32(0x6B43B8u);
        }
        if (sound == g.ld32(0x701A70u))
        {
            ret(ctx, 0x6B0000u);
            return;
        }
        if (!playSound(sound))
            ret(ctx, 0);
        else
            retVoid(ctx);
        return;
    }
    if (key != 1)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t ok = playerCheck();
    if (ok != 0)
    {
        ret(ctx, ok);
        return;
    }
    playSound(g.ld32(0x6BF050u));
    g.st32(menu + 0x158u, g.ld32(menu + 0x164u));
    call(rdram, ctx, runtime, 0x1AFA18u, {menu, 0, 1});
    g.st32(menu + 0x150u, 2);
    ret(ctx, 2);
}
