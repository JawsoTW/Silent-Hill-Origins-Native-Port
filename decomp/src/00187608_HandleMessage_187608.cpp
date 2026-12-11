// 0x187608 HandleMessage_187608(player, msg): the message handler of a streamed-sound player. By the id *msg:
//  - obj+0x44 (play): logs it, marks the player starting (+0x68), replaces its stream (+0x94, New_185B18 from
//    +0x78 / +0x8C / +0x90 / the float +0x7C) and listens for the stream id (0x6F8878) on its ref list (+0x38);
//  - the stream id: while starting, clears 0x3386B8 and starts the stream; when that worked and the sound bank
//    (0x3382F0) is idle (or there is no stream) it notifies the "started" ref (0x6CBCF0) with the name (+0x54), marks
//    it playing (+0x64), tells the game state (0x33870C->+0xC) when +0x74 asks, and stops listening; else logs a
//    failure. When not starting but +0x6C is set (stopping), notifies the "stopped" ref (0x6CBD00), marks it done
//    (+0x70) and stops listening;
//  - 0x6CBCF8 (stop by name): while playing and the names match, logs it, drops the stream, sets 0x3386B8, notifies
//    its own ref (+0x4C), clears playing / done, tells the game state (0) when +0x74 asks and resets the bank;
//  - 0x6CBD08 (fade out): while playing, marks it stopping and listens again; 0x6CBD10 (query): while playing,
//    answers 1 at msg+4, and when neither stopping nor done and the scene (0x338A30->+0x18) is up, does the same.
// Returns the value left in v0 (0x6A0000 / 0x6D0000 from a lui in a delay slot on two paths).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x187608, HandleMessage_187608, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t refPair = frame.at(0);
    const uint32_t refs = player + 0x38, streamId = 0x6F8878u, empty = 0x701A70u;
    const auto log = [&](uint32_t level, uint32_t text) { return call(rdram, ctx, runtime, 0x1691F0u, {level, text, 0}); };
    const auto nameOf = [&](uint32_t ref) { return ref != 0 ? g.ld32(ref + 0x14) : 0u; };
    // NotifyAndRelease (0x1FF460) on a live ref, with `data` behind it
    const auto notify = [&](uint32_t ref, uint32_t data) {
        if (ref == g.ld32(empty) || g.ld32(ref) == 0)
            return;
        g.st32(refPair, ref);
        g.st32(refPair + 4, data);
        call(rdram, ctx, runtime, 0x1FF460u, {refPair});
    };
    const auto listen = [&]() { return call(rdram, ctx, runtime, 0x1FF260u, {refs, streamId, 0, 0xFFFF}); }; // Call1FECD8IfNot701A70

    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(player + 0x44))
    {
        call(rdram, ctx, runtime, 0x1691F0u, {2, 0x698800u, 0, nameOf(id)});
        g.st32(player + 0x68, 1);
        if (const uint32_t stream = g.ld32(player + 0x94); stream != 0)
            call(rdram, ctx, runtime, 0x185B98u, {stream}); // DeleteObject_185B98
        ctx->f[12] = g.ldf(player + 0x7C);
        g.st32(player + 0x94, call(rdram, ctx, runtime, 0x185B18u, {g.ld32(player + 0x78), g.ld32(player + 0x8C), g.ld32(player + 0x90)}));
        return ret(ctx, listen());
    }
    if (id == g.ld32(streamId))
    {
        if (g.ld32(player + 0x68) != 0)
        {
            g.st32(0x3386B8u, 0);
            bool ready = true;
            if (const uint32_t stream = g.ld32(player + 0x94); stream != 0)
            {
                ready = false;
                if (call(rdram, ctx, runtime, 0x184CA0u, {stream}) != 0) // StartStream_184CA0
                    ready = call(rdram, ctx, runtime, 0x10E8E0u, {g.ld32(0x3382F0u)}) == 0; // IsIdle13E8
            }
            if (!ready)
                return ret(ctx, log(5, 0x698848u));
            log(5, 0x698828u);
            notify(g.ld32(0x6CBCF0u), player + 0x54);
            g.st32(player + 0x64, 1);
            g.st32(player + 0x68, 0);
            if (g.ld32(player + 0x74) != 0)
                call(rdram, ctx, runtime, 0x1789E0u, {g.ld32(g.ld32(0x33870Cu) + 0xC), 1}); // SetGlobal3384B0
            return (static_cast<void>(call(rdram, ctx, runtime, 0x1FEC30u, {refs, streamId})), retVoid(ctx)); // ReleaseRef
        }
        if (g.ld32(player + 0x6C) == 0)
            return ret(ctx, 0);
        log(4, 0x698898u);
        notify(g.ld32(0x6CBD00u), player + 0x54);
        g.st32(player + 0x6C, 0);
        g.st32(player + 0x70, 1);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FEC30u, {refs, streamId})), retVoid(ctx)); // ReleaseRef
    }
    if (id == g.ld32(0x6CBCF8u))
    {
        if (g.ld32(player + 0x64) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x197160u, {g.ld32(player + 0x54), g.ld32(g.ld32(msg + 4))}) == 0) // StrEqual
            return ret(ctx, 0x6A0000u);
        call(rdram, ctx, runtime, 0x1691F0u, {4, 0x6988B8u, 0, nameOf(g.ld32(player + 0x4C))});
        if (const uint32_t stream = g.ld32(player + 0x94); stream != 0)
        {
            call(rdram, ctx, runtime, 0x185B98u, {stream}); // DeleteObject_185B98
            g.st32(player + 0x94, 0);
        }
        g.st32(0x3386B8u, 1);
        notify(g.ld32(player + 0x4C), 0);
        g.st32(player + 0x64, 0);
        g.st32(player + 0x70, 0);
        if (g.ld32(player + 0x74) != 0)
            call(rdram, ctx, runtime, 0x1789E0u, {g.ld32(g.ld32(0x33870Cu) + 0xC), 0}); // SetGlobal3384B0
        return (static_cast<void>(call(rdram, ctx, runtime, 0x10E398u, {g.ld32(0x3382F0u)})), retVoid(ctx)); // SetFieldCOnce
    }
    // fade out, and a query that may start one
    const auto fadeOut = [&](uint32_t text) {
        log(2, text);
        g.st32(player + 0x6C, 1);
        uint32_t v0 = listen();
        if (const uint32_t stream = g.ld32(player + 0x94); stream != 0)
            v0 = call(rdram, ctx, runtime, 0x185B90u, {stream}); // DoNothing_185B90
        return v0;
    };
    if (id == g.ld32(0x6CBD08u))
    {
        if (g.ld32(player + 0x64) == 0)
            return ret(ctx, 0);
        return ret(ctx, fadeOut(0x6988E0u));
    }
    if (id != g.ld32(0x6CBD10u))
        return ret(ctx, 0x6D0000u);
    if (g.ld32(player + 0x64) == 0)
        return ret(ctx, 0);
    g.st32(msg + 4, 1);
    if (const uint32_t stopping = g.ld32(player + 0x6C); stopping != 0)
        return ret(ctx, stopping);
    if (const uint32_t done = g.ld32(player + 0x70); done != 0)
        return ret(ctx, done);
    const uint32_t scene = g.ld32(0x338A30u);
    if ((scene != 0 ? g.ld32(scene + 0x18) : 0u) == 0)
        return ret(ctx, scene);
    ret(ctx, fadeOut(0x698908u));
}
