// 0x16F588 HandleMessage_16F588(obj, msg): for the message obj->+0x44 it unregisters that and registers 0x6F8898 on
// the list +0x38 (ReleaseRef 0x1FEC30, Call1FECD8IfNot701A70 0x1FF260 with 0, 0x8000), calls SetGlobal339CEC
// (0x1D75F8), plays the sound ref 0x6B4358, then func_10D908 (0x10D908)(0x3382F0, 0, 1, 1) and func_1EFC50
// (0x1EFC50)(0x6B4120, 0, 1, 1, 0, 1.0). For the message 0x6F8898, unless HasNonZero10_6B4120 (0x1EF8E0), it
// unregisters 0x6F8898 and plays the sound ref obj->+0x4C. A sound ref plays (NotifyAndRelease 0x1FF460 on the stack
// pair {ref, 0}) when it is not the empty ref 0x701A70 and is live.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16F588, HandleMessage_16F588, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t pair = frame.at(0), list = obj + 0x38;
    constexpr uint32_t kOff = 0x6F8898u;
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 4, id);
    setReg(ctx, 5, obj + 0x44);
    // a sound ref: played when it is not the empty one and is live (a1 is left as it is)
    const auto play = [&](uint32_t ref) {
        const uint32_t empty = g.ld32(0x701A70u);
        setReg(ctx, 2, empty);
        if (ref == empty)
            return;
        setReg(ctx, 2, g.ld32(ref));
        if (g.ld32(ref) == 0)
            return;
        g.st32(pair, ref);
        g.st32(pair + 4, 0);
        setReg(ctx, 4, pair);
        call(rdram, ctx, runtime, 0x1FF460u);
    };
    if (id == g.ld32(obj + 0x44))
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x44});
        call(rdram, ctx, runtime, 0x1FF260u, {list, kOff, 0, 0x8000u});
        call(rdram, ctx, runtime, 0x1D75F8u);
        const uint32_t ref = g.ld32(0x6B4358u);
        setReg(ctx, 3, ref);
        setReg(ctx, 4, 0x700000u);
        if (ref != g.ld32(0x701A70u))
        {
            setReg(ctx, 4, pair);
            if (g.ld32(ref) != 0)
            {
                g.st32(pair, ref);
                g.st32(pair + 4, 0);
                call(rdram, ctx, runtime, 0x1FF460u);
            }
        }
        call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0, 1, 1});
        ctx->f[12] = 1.0f;
        call(rdram, ctx, runtime, 0x1EFC50u, {g.ld32(0x6B4120u), 0, 1, 1, 0});
        return retVoid(ctx);
    }
    const uint32_t off = g.ld32(kOff);
    setReg(ctx, 2, off);
    if (id != off)
        return retVoid(ctx);
    if (call(rdram, ctx, runtime, 0x1EF8E0u) != 0)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x1FEC30u, {list, kOff});
    const uint32_t ref = g.ld32(obj + 0x4C);
    setReg(ctx, 4, ref);
    const uint32_t empty = g.ld32(0x701A70u);
    setReg(ctx, 3, empty);
    setReg(ctx, 2, 0x700000u);
    if (ref == empty)
        return retVoid(ctx);
    (void)play;
    setReg(ctx, 2, g.ld32(ref));
    if (g.ld32(ref) == 0)
        return retVoid(ctx);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    setReg(ctx, 4, pair);
    call(rdram, ctx, runtime, 0x1FF460u);
    retVoid(ctx);
}
