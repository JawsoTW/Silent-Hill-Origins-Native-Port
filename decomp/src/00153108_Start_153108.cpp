// 0x153108 Start_153108(obj): func_152B60 (0x152B60)(obj), obj->+0x44 = 1, 0x3385F4 = 1, 0x3385F8 = 0x3385FC = 0,
// SetGlobal339CEC (0x1D75F8)(0x340000...), plays the sound ref 0x6B46C8 (NotifyAndRelease 0x1FF460 with the stack
// pair {ref, &zero word}) when it is not the empty ref 0x701A70 and is live, clears obj->+0x88, and with obj->+0x48
// set passes obj->+0x84 to the message "GameMessageActiv..." 0x692670 (FindOrCreate_6B4144 0x1F48D0,
// FindOrAddByName 0x1F4F58 with 1, Call1F5080Mode1Ref 0x1F4BB8 with 1). Then plays the refs 0x6B4348 and 0x6CBCC8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x153108, Start_153108, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t pair = frame.at(0), zero = frame.at(0x10);
    call(rdram, ctx, runtime, 0x152B60u);
    g.st32(obj + 0x44, 1);
    g.st32(0x3385F4u, 1);
    g.st32(0x3385FCu, 0);
    g.st32(0x3385F8u, 0);
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 3, 1);
    call(rdram, ctx, runtime, 0x1D75F8u, {0x340000u, 0x340000u});
    // a sound ref: played when it is not the empty one and is live. refInA1: the game loads the ref into a1 (else
    // a0); a0 becomes the pair once the ref is not the empty one.
    const auto play = [&](uint32_t holder, bool refInA1, uint32_t second) {
        const uint32_t ref = g.ld32(holder), empty = g.ld32(0x701A70u);
        setReg(ctx, 3, empty);
        setReg(ctx, refInA1 ? 5 : 4, ref);
        if (ref == empty)
            return;
        if (refInA1)
            setReg(ctx, 4, pair);
        setReg(ctx, 2, g.ld32(ref));
        if (g.ld32(ref) == 0)
            return;
        g.st32(pair, ref);
        g.st32(pair + 4, second);
        setReg(ctx, 4, pair);
        call(rdram, ctx, runtime, 0x1FF460u);
    };
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 6, zero);
    g.st32(zero, 0);
    play(0x6B46C8u, true, zero);
    const uint32_t flag = g.ld32(obj + 0x48);
    g.st32(obj + 0x88, 0);
    if (flag != 0)
    {
        const uint32_t value = g.ld32(obj + 0x84);
        if (const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u); root != 0)
        {
            if (const uint32_t message = call(rdram, ctx, runtime, 0x1F4F58u, {root, 0x692670u, 1}); message != 0)
                call(rdram, ctx, runtime, 0x1F4BB8u, {message, value, 1});
            else
                setReg(ctx, 4, 0);
        }
        else
            setReg(ctx, 4, 0);
    }
    play(0x6B4348u, false, 0);
    setReg(ctx, 2, 0x6D0000u);
    play(0x6CBCC8u, true, 0);
    retVoid(ctx);
}
