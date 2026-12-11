// 0x191720 HandleMessage_191720(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj+0x40, msg), then by the message id:
// - obj+0xE4's while +0xE0 is set: calls obj's handler (vtable obj+0x30: +0x54 at obj + the half +0x50).
// - 0x6F8880's: Shutdown_192070 (0x192070)(obj) when +0x100 is set; else, when +0x104 is set, removes the clump +0xDC
//   from the world +0xD8 (WorldRemoveClump25E668 (0x25E668), then +0xDC = 0) when both are set, calls
//   FindThenApply_17BA68 (0x17BA68)(the word 0x33870C, +0xD4), clears +0x104 and releases the ref obj+0x78
//   (ReleaseRef (0x1FEC30)(obj+0x78, 0x6F8880)).
// - 0x6F8898's: when +0x104 or +0x100 is set, releases obj+0x78 from 0x6F8898 and takes 0x6F8880 into it
//   (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x78, 0x6F8880, 0, 0x8000)).
// - 0x6BF898's: with +0xC4 set, obj+0xC8 = func_18D538 (0x18D538)(the word 0x338B2C, +0xC4).
// - 0x6BF880's while +0xE0 is clear: calls obj's handler as above.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x191720, HandleMessage_191720, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const auto callHandler = [&]() {
        const uint32_t vtable = g.ld32(obj + 0x30);
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x50));
        const uint32_t fn = g.ld32(vtable + 0x54);
        setReg(ctx, 3, fn);
        return call(rdram, ctx, runtime, fn, {obj + static_cast<uint32_t>(static_cast<int32_t>(adjust))});
    };
    call(rdram, ctx, runtime, 0x13C2F0u, {obj + 0x40});
    if (g.ld32(msg) == g.ld32(obj + 0xE4) && g.ld32(obj + 0xE0) != 0)
        return ret(ctx, callHandler());
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);
    if (id == g.ld32(0x6F8880u))
    {
        if (g.ld32(obj + 0x100) != 0)
            return (static_cast<void>(call(rdram, ctx, runtime, 0x192070u, {obj})), retVoid(ctx));
        if (g.ld32(obj + 0x104) == 0)
            return ret(ctx, 0);
        const uint32_t world = g.ld32(obj + 0xD8);
        if (world != 0)
        {
            const uint32_t clump = g.ld32(obj + 0xDC);
            if (clump != 0)
            {
                call(rdram, ctx, runtime, 0x25E668u, {clump, world});
                g.st32(obj + 0xDC, 0);
            }
        }
        call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(obj + 0xD4)});
        g.st32(obj + 0x104, 0);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x78, 0x6F8880u})), retVoid(ctx));
    }
    if (id == g.ld32(0x6F8898u))
    {
        if (g.ld32(obj + 0x104) == 0 && g.ld32(obj + 0x100) == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x78, 0x6F8898u});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x78, 0x6F8880u, 0, 0x8000})), retVoid(ctx));
    }
    if (id == g.ld32(0x6BF898u))
    {
        const uint32_t key = g.ld32(obj + 0xC4);
        if (key == 0)
            return ret(ctx, 0x340000u);
        g.st32(obj + 0xC8, call(rdram, ctx, runtime, 0x18D538u, {g.ld32(0x338B2Cu), key}));
        return ret(ctx, g.ld32(obj + 0xC8));
    }
    if (id != g.ld32(0x6BF880u))
        return ret(ctx, 0x6C0000u);
    const uint32_t busy = g.ld32(obj + 0xE0);
    if (busy != 0)
        return ret(ctx, busy);
    ret(ctx, callHandler());
}
