// 0x186000 HandleMessage_186000(scene, msg): a cutscene player's message handler. By the id *msg:
//  - a tick (0x6F8880 or 0x6F8898, step at msg+4 ->+8): while playing (+0x10) and not paused (+0x18), advances the
//    time +0x14 (back to 0 when IsSet_180F90 but not IsReady_6BFA38) and runs the next due event of each of its four
//    timed lists (time at +8): +0x24 sets the camera part (+0x1C = GetPart24FieldC), +0x28 notifies the event's ref
//    (+0xC), +0x2C sends a position (x +0xC, z +0x10, y -1) to the ref 0x6CBDB8, +0x30 sends a value (+0xC, -1) to
//    0x6CBDC0. When all four lists are done the scene resets (Reset_187038);
//  - a draw (0x6F8918): when not paused, with a camera (+0x1C / +0x20), Global338984_17F628 set, the game state
//    (0x339168->+0x150) at 0x1A / 0x1B and 0x3385F4 clear, draws it (ApplyWithTag) with render states 6 / 8 off,
//    then "restores" them from the addresses of the saved values (as the game does);
//  - pause (0x6F86B8 / 0x6CBCC8) and resume (0x6F86C0 / 0x6CBCD0) set / clear +0x18;
//  - play by name (0x6CBCF0, name at msg+4 ->+0): starts the first entry (+0xC, 0x4C bytes, +8 of them) with that
//    name (Start_186F58); stop (0x6CBCF8 / 0x6CBCD8) resets; any other id starts the entry whose +4 is that id.
// Returns the value left in v0 (constants from lui in delay slots on several paths).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x186000, HandleMessage_186000, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0), msg = arg(ctx, 1);
    setReg(ctx, 8, msg); // t0 keeps msg, seen by the first callee on some paths
    const Frame frame(ctx, 0x80);
    const uint32_t sent = frame.at(0), refPair = frame.at(0x10), savedState = frame.at(0x20);
    const uint32_t empty = 0x701A70u;
    const auto live = [&](uint32_t ref) { return ref != g.ld32(empty) && g.ld32(ref) != 0; };
    const auto reset = [&]() { return call(rdram, ctx, runtime, 0x187038u, {scene}); }; // Reset_187038
    const auto start = [&](uint32_t entry) { return call(rdram, ctx, runtime, 0x186F58u, {scene, entry}); }; // Start_186F58
    const uint32_t id = g.ld32(msg);

    if (id == g.ld32(0x6F8880u) || id == g.ld32(0x6F8898u))
    {
        const uint32_t step = g.ld32(msg + 4);
        if (step == 0)
            return ret(ctx, id == g.ld32(0x6F8880u) ? id : 0x700000u);
        if (g.ld32(scene + 0x10) == 0)
            return ret(ctx, 0);
        if (const uint32_t paused = g.ld32(scene + 0x18); paused != 0)
            return ret(ctx, paused);
        // PS2RECOMP-QUIRK: add.s / c.le.s go through the recompiler's FPU helpers.
        ctx->f[0] = add_s(g.ldf(scene + 0x14), g.ldf(step + 8));
        g.stf(scene + 0x14, ctx->f[0]);
        if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0 && call(rdram, ctx, runtime, 0x180FF0u, {}) == 0) // IsSet / IsReady
            g.st32(scene + 0x14, 0);
        // the list's first event when it is due; f0 is left holding the time (first list) or the event's time
        const auto due = [&](uint32_t list) {
            const uint32_t event = g.ld32(scene + list);
            if (event == 0)
                return 0u;
            const float when = g.ldf(event + 8), now = g.ldf(scene + 0x14);
            ctx->f[0] = list == 0x24 ? now : when;
            return le_s(when, now) ? event : 0u;
        };
        const auto next = [&](uint32_t list) { g.st32(scene + list, g.ld32(g.ld32(scene + list))); };
        if (due(0x24) != 0)
        {
            g.st32(scene + 0x1C, call(rdram, ctx, runtime, 0x187410u, {scene})); // GetPart24FieldC
            next(0x24);
        }
        if (const uint32_t event = due(0x28); event != 0)
        {
            const uint32_t ref = g.ld32(event + 0xC);
            if (live(ref))
            {
                g.st32(sent, ref);
                g.st32(sent + 4, 0);
                call(rdram, ctx, runtime, 0x1FF460u, {sent}); // NotifyAndRelease
            }
            next(0x28);
        }
        const float down = fbits(0xBF800000u);
        if (const uint32_t event = due(0x2C); event != 0)
        {
            const float z = g.ldf(event + 0x10), x = ctx->f[0] = g.ldf(event + 0xC);
            const uint32_t ref = g.ld32(0x6CBDB8u);
            g.stf(sent + 4, x);
            g.stf(sent + 8, down);
            g.stf(sent + 0xC, z);
            g.st32(sent, 0);
            if (live(ref))
            {
                g.st32(refPair, ref);
                g.st32(refPair + 4, sent);
                call(rdram, ctx, runtime, 0x1FF460u, {refPair}); // NotifyAndRelease
            }
            next(0x2C);
        }
        if (const uint32_t event = due(0x30); event != 0)
        {
            const float value = g.ldf(event + 0xC);
            ctx->f[0] = down;
            const uint32_t ref = g.ld32(0x6CBDC0u);
            g.stf(sent + 4, value);
            g.stf(sent + 8, down);
            g.st32(sent, 0);
            g.st32(sent + 0xC, 0);
            if (live(ref))
            {
                g.st32(refPair, ref);
                g.st32(refPair + 4, sent);
                call(rdram, ctx, runtime, 0x1FF460u, {refPair}); // NotifyAndRelease
            }
            next(0x30);
        }
        for (uint32_t list : {0x24u, 0x28u, 0x2Cu, 0x30u})
            if (const uint32_t left = g.ld32(scene + list); left != 0)
                return ret(ctx, left);
        return ret(ctx, reset());
    }

    if (id == g.ld32(0x6F8918u))
    {
        const uint32_t state = g.ld32(g.ld32(0x339168u) + 0x150) - 0x1A;
        if (g.ld32(scene + 0x18) != 0)
            return ret(ctx, state);
        if (g.ld32(scene + 0x1C) == 0 || g.ld32(scene + 0x20) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x17F628u, {}) == 0) // Global338984_17F628
            return ret(ctx, 0);
        if (state >= 2 || g.ld32(0x3385F4u) != 0)
            return ret(ctx, 0x340000u);
        const uint32_t engine = 0x730FD8u;
        const auto getState = [&](uint32_t s, uint32_t to) { call(rdram, ctx, runtime, g.ld32(engine + 0x14), {s, to}); };
        const auto setState = [&](uint32_t s, uint32_t v) { return call(rdram, ctx, runtime, g.ld32(engine + 0x10), {s, v}); };
        getState(6, savedState);
        getState(8, savedState + 4);
        setState(6, 0);
        setState(8, 0);
        ctx->f[12] = g.ldf(0x338AA8u);
        call(rdram, ctx, runtime, 0x2173B0u, {g.ld32(scene + 0x20), g.ld32(scene + 0x1C), 0x338A98u, 0x338AB0u, g.ld32(0x338AB4u)}); // ApplyWithTag
        setState(6, savedState); // the address, not the saved value
        return ret(ctx, setState(8, savedState + 4));
    }

    if (id == g.ld32(0x6F86B8u) || id == g.ld32(0x6CBCC8u))
    {
        g.st32(scene + 0x18, 1);
        return ret(ctx, 1);
    }
    if (id == g.ld32(0x6F86C0u) || id == g.ld32(0x6CBCD0u))
    {
        g.st32(scene + 0x18, 0);
        return ret(ctx, 0x6D0000u);
    }
    if (id == g.ld32(0x6CBCF0u))
    {
        const uint32_t name = g.ld32(msg + 4);
        if (name == 0)
            return ret(ctx, 0x6D0000u);
        if (g.ld32(name) == 0)
            return ret(ctx, 0);
        for (int32_t k = 0; k < int32_t(g.ld32(scene + 8)); ++k)
        {
            const uint32_t entryName = g.ld32(g.ld32(scene + 0xC) + 0x4C * uint32_t(k));
            if (entryName != 0 && call(rdram, ctx, runtime, 0x197160u, {entryName, g.ld32(name)}) != 0) // StrEqual
                return ret(ctx, start(uint32_t(k)));
        }
        return ret(ctx, 0);
    }
    if (id == g.ld32(0x6CBCF8u) || id == g.ld32(0x6CBCD8u))
        return ret(ctx, reset());
    const int32_t count = int32_t(g.ld32(scene + 8));
    for (int32_t k = 0; k < count; ++k)
    {
        const int64_t offset = int64_t(k) * 0x4C;
        ctx->lo = sext(uint32_t(offset));
        ctx->hi = sext(uint32_t(uint64_t(offset) >> 32));
        if (g.ld32(uint32_t(offset) + g.ld32(scene + 0xC) + 4) == g.ld32(msg))
        {
            setReg(ctx, 7, uint32_t(count)); // a3 = the count, seen by Start
            return ret(ctx, start(uint32_t(k)));
        }
    }
    ret(ctx, 0);
}
