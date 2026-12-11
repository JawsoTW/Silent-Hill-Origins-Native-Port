// 0x1B76F8 HandleButton_1B76F8(obj, button, f12): a menu page's button handler with a back history. Unless it is
// locked (+0x260) or the button is another one, it handles:
//  - confirm (0, or 5 as an alternative): first a mode +0x2F0 not 4 is set to 4. Otherwise with a next page +0x26C
//    the current page +0x268 is pushed on the history list +0x270 {count, head, tail} (a new 12-byte node {page,
//    next, prev} at the tail), the next page becomes current, the scroll +0x284 goes up by 10, +0x2BC = 1, +0x2C4 = 0,
//    the sound *0x6B4398 plays and the repeat time *0x3392A0 is cleared. With no next page, button 0 goes to the
//    action (below) when +0x264 is set, else to the base handler 0x1AE9B0 as button 3; 5 is refused (below).
//  - back (4): with history, the last pushed page (the tail's) becomes current (the current one becomes the next),
//    the scroll goes down by 10, the first node holding that page is unlinked and freed, +0x2C0 = 0, +0x2B8 = 1, the
//    sound *0x6B4390 plays and the repeat time is cleared. With no history it is refused.
//  - refused: the sound *0x6B43C0 plays (the repeat time *0x3392A0 set to now 0x1D8728()) at most every 10 ticks.
// Any other button (or all when locked) that is one of the action buttons 0x1B3888() / 0x1B3898() runs the action when
// +0x264 is set: 0x1AFB78(*0x339168, 1, 1) and the sound *0x6B43B8. Everything else goes to the base handler.
// Sounds play only when not the null sound *0x701A70 and with data (0x1FF460 on a stack pair {sound, 0}).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B76F8, HandleButton_1B76F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80); // the sound pair at +0, the popped page at +0x10, f20 saved at +0x70
    constexpr uint32_t kRepeatTime = 0x3392A0u, kNullSound = 0x701A70u;
    const uint32_t obj = arg(ctx, 0), button = arg(ctx, 1);
    const uint32_t history = obj + 0x270u; // {count, head, tail}; nodes {page, next +4, prev +8}
    const float savedF20 = ctx->f[20];
    ctx->f[20] = ctx->f[12];
    auto done = [&] { ctx->f[20] = savedF20; retVoid(ctx); };
    auto baseHandler = [&](uint32_t asButton) {
        ctx->f[12] = ctx->f[20];
        call(rdram, ctx, runtime, 0x1AE9B0u, {obj, asButton});
        done();
    };
    // plays a sound unless it is the null one or empty; v0 as the game leaves it
    auto playSound = [&](uint32_t sound, uint32_t v0IfNull) {
        if (sound == g.ld32(kNullSound))
            return setReg(ctx, 2, v0IfNull);
        if (g.ld32(sound) == 0)
            return setReg(ctx, 2, 0);
        g.st32(frame.at(0), sound);
        g.st32(frame.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    };
    auto runAction = [&] {
        call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 1u, 1u});
        playSound(g.ld32(0x6B43B8u), g.ld32(kNullSound));
        done();
    };
    auto refuse = [&] {
        const int32_t now = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1D8728u));
        if (static_cast<int32_t>(g.ld32(kRepeatTime)) + 10 < now)
        {
            setReg(ctx, 5, g.ld32(0x6B43C0u)); // a1: the game loads the sound there
            playSound(g.ld32(0x6B43C0u), 0x6B0000u);
            g.st32(kRepeatTime, static_cast<uint32_t>(now));
        }
        else
            setReg(ctx, 2, 0);
        done();
    };

    if (g.ld32(obj + 0x260u) == 0 && (button == 0 || button == 5))
    {
        if (g.ld32(obj + 0x2F0u) != 4)
        {
            g.st32(obj + 0x2F0u, 4);
            setReg(ctx, 2, 4);
            return done();
        }
        if (g.ld32(obj + 0x26Cu) != 0)
        {
            const uint32_t page = g.ld32(obj + 0x268u);
            const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xCu}); // operator new
            g.st32(node, page);
            const uint32_t tail = g.ld32(history + 8u);
            g.st32(node + 4u, 0);
            g.st32(node + 8u, tail);
            if (const uint32_t last = g.ld32(history + 8u))
                g.st32(last + 4u, node);
            if (g.ld32(history + 4u) == 0)
                g.st32(history + 4u, node);
            g.st32(history + 8u, node);
            g.st32(obj + 0x2BCu, 1);
            const uint32_t count = g.ld32(history), scroll = g.ld32(obj + 0x284u), next = g.ld32(obj + 0x26Cu);
            g.st32(history, count + 1);
            g.st32(obj + 0x268u, next);
            g.st32(obj + 0x284u, scroll + 10);
            g.st32(obj + 0x2C4u, 0);
            setReg(ctx, 5, 0x700000u); // a1 / a2: address halves the game left there (the sound sees them)
            setReg(ctx, 6, 0x6B0000u);
            playSound(g.ld32(0x6B4398u), 0);
            g.st32(kRepeatTime, 0);
            setReg(ctx, 2, 0x340000u); // the game's v0: the address half of the repeat time
            return done();
        }
        if (button != 0)
            return refuse();
        if (g.ld32(obj + 0x264u) != 0)
            return runAction();
        return baseHandler(3);
    }
    if (g.ld32(obj + 0x260u) == 0 && button == 4)
    {
        if (g.ld32(history) == 0)
            return refuse();
        const uint32_t tail = g.ld32(history + 8u), page = g.ld32(tail);
        g.st32(frame.at(0x10u), page);
        setReg(ctx, 5, page); // a1 (the delete and the sound see it)
        if (page == 0)
        {
            setReg(ctx, 2, tail); // v0 as the game leaves it
            return done();
        }
        const uint32_t scroll = g.ld32(obj + 0x284u), current = g.ld32(obj + 0x268u);
        g.st32(obj + 0x268u, page);
        g.st32(obj + 0x26Cu, current);
        g.st32(obj + 0x284u, scroll - 10);
        uint32_t node = g.ld32(history + 4u);
        while (node != 0 && g.ld32(node) != page)
            node = g.ld32(node + 4u);
        if (node != 0)
        {
            const uint32_t prev = g.ld32(node + 8u);
            if (prev == 0)
                g.st32(history + 4u, g.ld32(node + 4u));
            else
                g.st32(prev + 4u, g.ld32(node + 4u));
            const uint32_t next = g.ld32(node + 4u);
            if (next == 0)
                g.st32(history + 8u, g.ld32(node + 8u));
            else
                g.st32(next + 8u, g.ld32(node + 8u));
            call(rdram, ctx, runtime, 0x2022E0u, {node}); // operator delete
            g.st32(history, g.ld32(history) - 1);
        }
        g.st32(obj + 0x2C0u, 0);
        g.st32(obj + 0x2B8u, 1);
        playSound(g.ld32(0x6B4390u), g.ld32(kNullSound));
        g.st32(kRepeatTime, 0);
        return done();
    }
    // the other buttons
    if (button == call(rdram, ctx, runtime, 0x1B3888u) || button == call(rdram, ctx, runtime, 0x1B3898u))
    {
        if (g.ld32(obj + 0x264u) != 0)
            return runAction();
    }
    baseHandler(button);
}
