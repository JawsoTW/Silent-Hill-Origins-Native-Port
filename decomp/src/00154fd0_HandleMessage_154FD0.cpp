// 0x154FD0 HandleMessage_154FD0(menu, msg): the button ids in 0x6B46D0 / 0x6B46D8 / 0x6B46E0 clear menu+0xAC and,
// while menu+0xA8 is 0, pick the menu mode from the settings object 0x338B2C (its +0x6C, or GetPartE0UnlessKind11
// (0x191330) when its +0xE4 is set, which also reads the ref 0x6B43E8): kind 2 / none clears menu+0x44, kind 3 sets it,
// then Reset_1563D0 (0x1563D0). Once +0xA8 is set they start the fade (StartFadeF0 (0x1564A8)) and, with the button
// down (*(msg+4)), step the selection: 0x6B46D0 down (StopAndSet_156510 (0x156510)(menu, 0), +0xC4 = 0, +0xB8 = 1),
// 0x6B46D8 up (StopAndSet(menu, 1), +0xC8 = 0, +0xBC = 1), the third toggles (Toggle_156578 (0x156578), +0xC0 = 0,
// +0xB4 = 1); with the button up they read the ref 0x6B43F0. The id in 0x6BF050 clears +0xDC / +0xE0 / +0xA8 and
// drops the refs 0x6F8880 / 0x6F8918; those two ids with data run func_154DF8 (0x154DF8)(menu, data) (f12 = data+4)
// or SetupDraw_1548E0 (0x1548E0)(menu, data+0xC). Returns the last callee's answer or the value left in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x154FD0, HandleMessage_154FD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id); // a2 = the id, as the callees below see it
    const uint32_t down = 0x6B46D0u, up = 0x6B46D8u, third = 0x6B46E0u;
    const uint32_t empty = 0x701A70u;
    // reads a live ref into a {ref, answer} pair on the stack (NotifyAndRelease)
    const auto readRef = [&](uint32_t ref) {
        const uint32_t pair = frame.at(0);
        g.st32(pair, ref);
        g.st32(pair + 4, 0);
        return call(rdram, ctx, runtime, 0x1FF460u, {pair});
    };

    if (id == g.ld32(down) || id == g.ld32(up) || id == g.ld32(third))
    {
        const uint32_t pressed = g.ld32(g.ld32(msg + 4));
        const uint32_t active = g.ld32(menu + 0xA8);
        g.st32(menu + 0xAC, 0);
        if (active == 0)
        {
            const uint32_t settings = g.ld32(0x338B2Cu);
            uint32_t part;
            if (g.ld32(settings + 0xE4) == 0)
                part = g.ld32(settings + 0x6C);
            else
            {
                part = call(rdram, ctx, runtime, 0x191330u, {settings});
                const uint32_t ref = g.ld32(0x6B43E8u);
                if (ref != g.ld32(empty) && g.ld32(ref) != 0)
                    readRef(ref);
            }
            if (part == 0)
                g.st32(menu + 0x44, 0);
            else
            {
                const uint32_t kind = g.ld32(part + 0x50);
                if (kind == 2)
                    g.st32(menu + 0x44, 0);
                else if (kind == 3)
                    g.st32(menu + 0x44, 1);
            }
            return (static_cast<void>(call(rdram, ctx, runtime, 0x1563D0u, {menu})), retVoid(ctx));
        }
        call(rdram, ctx, runtime, 0x1564A8u, {menu});
        if (pressed != 0)
        {
            const uint32_t button = g.ld32(msg);
            if (button == g.ld32(down))
            {
                g.st32(menu + 0xA0, g.ld32(menu + 0xA0) - 1);
                call(rdram, ctx, runtime, 0x156510u, {menu, 0});
                g.st32(menu + 0xC4, 0);
                g.st32(menu + 0xB8, 1);
            }
            else if (button == g.ld32(up))
            {
                g.st32(menu + 0xA0, g.ld32(menu + 0xA0) + 1);
                call(rdram, ctx, runtime, 0x156510u, {menu, 1});
                g.st32(menu + 0xC8, 0);
                g.st32(menu + 0xBC, 1);
            }
            else
            {
                call(rdram, ctx, runtime, 0x156578u, {menu});
                g.st32(menu + 0xC0, 0);
                g.st32(menu + 0xB4, 1);
            }
            return ret(ctx, 1);
        }
        if (g.ld32(msg) != g.ld32(down))
            g.ld32(up); // the game reads it and drops it
        const uint32_t ref = g.ld32(0x6B43F0u);
        if (ref == g.ld32(empty))
            return ret(ctx, 0x6B0000u); // the lui left in v0
        if (g.ld32(ref) == 0)
            return ret(ctx, 0);
        return ret(ctx, readRef(ref));
    }

    if (id == g.ld32(0x6BF050u))
    {
        g.st32(menu + 0xDC, 0);
        g.st32(menu + 0xE0, 0);
        g.st32(menu + 0xA8, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {menu + 0x38, 0x6F8880u});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FEC30u, {menu + 0x38, 0x6F8918u})), retVoid(ctx));
    }
    const uint32_t first = g.ld32(0x6F8880u);
    if (id != first && id != g.ld32(0x6F8918u))
        return ret(ctx, 0x700000u); // the lui left in v0
    const uint32_t data = g.ld32(msg + 4);
    if (data == 0)
        return ret(ctx, 0x700000u);
    if (id != first)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1548E0u, {menu, g.ld32(data + 0xC)})), retVoid(ctx));
    ctx->f[12] = g.ldf(data + 4);
    (static_cast<void>(call(rdram, ctx, runtime, 0x154DF8u, {menu, data})), retVoid(ctx));
}
