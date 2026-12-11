// 0x156FB0 HandleMessage_156FB0(obj, msg): by the message id:
// - 0x6F8880's with data: fades both light sets obj+8 / +0xC that exist (FadeLights158930 (0x158930)(set) with the
//   data's time +8 in f12), then func_157160 (0x157160)(obj) with it.
// - 0x6B46A0's: builds the light sets from the resources 0x33860C / 0x338610 (FindResource_1B44D0 (0x1B44D0)):
//   InitArray_158828 (0x158828)(func_202160 (0x202160)(12), resource count +0, 0x20) or 0 into obj+8 / +0xC, then
//   takes the ref 0x6F8880 into obj (Call1FECD8IfNot701A70 (0x1FF260)(obj, 0x6F8880, 0, 0x8000)).
// - 0x6B46A8's: releases obj's 0x6F8880 ref (ReleaseRef (0x1FEC30)), destroys the light sets (Destroy_1588C8
//   (0x1588C8)(set, 3), then 0), calls ReleaseField4_15D170 (0x15D170) on each of the four slots obj+0x710 (0x50
//   bytes) with +4 set and clears +0x850.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x156FB0, HandleMessage_156FB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t tick = g.ld32(0x6F8880u);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id);
    setReg(ctx, 7, 0x6F8880u);
    if (id == tick)
    {
        const uint32_t data = g.ld32(msg + 4);
        if (data == 0)
            return ret(ctx, tick);
        for (const uint32_t off : {8u, 0xCu})
        {
            const uint32_t set = g.ld32(obj + off);
            if (set != 0)
            {
                ctx->f[12] = g.ldf(data + 8);
                call(rdram, ctx, runtime, 0x158930u, {set});
            }
        }
        ctx->f[12] = g.ldf(data + 8);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x157160u, {obj})), retVoid(ctx));
    }
    if (id == g.ld32(0x6B46A0u))
    {
        const uint32_t first = call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(0x33860Cu)});
        const uint32_t second = call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(0x338610u)});
        uint32_t lights = 0;
        if (first != 0)
        {
            const uint32_t block = call(rdram, ctx, runtime, 0x202160u, {12});
            lights = call(rdram, ctx, runtime, 0x158828u, {block, g.ld32(first), 0x20});
        }
        g.st32(obj + 8, lights);
        lights = 0;
        if (second != 0)
        {
            const uint32_t block = call(rdram, ctx, runtime, 0x202160u, {12});
            lights = call(rdram, ctx, runtime, 0x158828u, {block, g.ld32(second), 0x20});
        }
        g.st32(obj + 0xC, lights);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8880u, 0, 0x8000})), retVoid(ctx));
    }
    if (id != g.ld32(0x6B46A8u))
        return ret(ctx, 0x6B0000u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8880u});
    for (const uint32_t off : {8u, 0xCu})
    {
        const uint32_t set = g.ld32(obj + off);
        if (set != 0)
        {
            call(rdram, ctx, runtime, 0x1588C8u, {set, 3});
            g.st32(obj + off, 0);
        }
    }
    uint32_t result = 0;
    for (uint32_t slot = obj + 0x710, k = 0; k < 4; ++k, slot += 0x50)
    {
        result = g.ld32(slot + 4);
        if (result != 0)
            result = call(rdram, ctx, runtime, 0x15D170u, {slot});
    }
    g.st32(obj + 0x850, 0);
    ret(ctx, result);
}
