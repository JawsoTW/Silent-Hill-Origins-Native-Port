// 0x19B798 HandleMessage_19B798(obj, msg): by the message id:
// - obj+0x4C's: Start_19BB08 (0x19BB08)(obj) when +0x70 is set, or when +0x38 is set and the clip +0x40 is not
//   flagged 2 (+0x4C).
// - obj+0x54's: SetActiveNow (0x2E1E70)(clip, 0) and releases the sound ref +0x5C when it is live (NotifyAndRelease
//   (0x1FF460)({ref, 0})).
// - 0x6F8880's: while +0x38 is set, the clip is not flagged 2 and +0x9C is set, releases a live +0x5C and clears
//   +0x9C; then StepLevel_19B958 (0x19B958)(obj).
// - +0x78's / +0x80's: obj+0x88 = 1 / 2.
// - 0x6F8110's / 0x6F8118's / 0x6F8128's / 0x6F8120's: MarkIfKey94 (0x19BBB8) / MarkIfKey94_2 (0x19BB88) /
//   Start_19BC60 (0x19BC60) / StopOnMessage_19BBE8 (0x19BBE8)(obj).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19B798, HandleMessage_19B798, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const uint32_t box = frame.at(0);
    const auto release = [&](uint32_t ref) {
        g.st32(box, ref);
        g.st32(box + 4, 0);
        return call(rdram, ctx, runtime, 0x1FF460u, {box});
    };
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x4C))
    {
        if (g.ld32(obj + 0x70) == 0)
        {
            if (g.ld32(obj + 0x38) == 0)
                return ret(ctx, 0);
            const uint32_t flagged = g.ld32(g.ld32(obj + 0x40) + 0x4C) & 2;
            if (flagged != 0)
                return ret(ctx, flagged);
        }
        return (static_cast<void>(call(rdram, ctx, runtime, 0x19BB08u, {obj})), retVoid(ctx));
    }
    if (id == g.ld32(obj + 0x54))
    {
        call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(obj + 0x40), 0});
        const uint32_t ref = g.ld32(obj + 0x5C);
        if (ref == g.ld32(0x701A70u))
            return ret(ctx, 0x700000u);
        if (g.ld32(ref) == 0)
            return ret(ctx, 0);
        return ret(ctx, release(ref));
    }
    if (id == g.ld32(0x6F8880u))
    {
        if (g.ld32(obj + 0x38) != 0 && (g.ld32(g.ld32(obj + 0x40) + 0x4C) & 2) == 0 && g.ld32(obj + 0x9C) != 0)
        {
            const uint32_t ref = g.ld32(obj + 0x5C);
            if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
                release(ref);
            g.st32(obj + 0x9C, 0);
        }
        return (static_cast<void>(call(rdram, ctx, runtime, 0x19B958u, {obj})), retVoid(ctx));
    }
    if (id == g.ld32(obj + 0x78))
    {
        g.st32(obj + 0x88, 1);
        return ret(ctx, 1);
    }
    if (id == g.ld32(obj + 0x80))
    {
        g.st32(obj + 0x88, 2);
        return ret(ctx, 2);
    }
    if (id == g.ld32(0x6F8110u))
        return (static_cast<void>(call(rdram, ctx, runtime, 0x19BBB8u, {obj})), retVoid(ctx));
    if (id == g.ld32(0x6F8118u))
        return (static_cast<void>(call(rdram, ctx, runtime, 0x19BB88u, {obj})), retVoid(ctx));
    if (id == g.ld32(0x6F8128u))
        return (static_cast<void>(call(rdram, ctx, runtime, 0x19BC60u, {obj})), retVoid(ctx));
    if (id == g.ld32(0x6F8120u))
        return (static_cast<void>(call(rdram, ctx, runtime, 0x19BBE8u, {obj})), retVoid(ctx));
    ret(ctx, 0x700000u);
}
