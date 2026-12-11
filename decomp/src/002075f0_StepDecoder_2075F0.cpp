// 0x2075F0 StepDecoder(dec): one step of a decoder's state machine (state at +0x14, 0xC8..0xD2; the jump table at
// 0x6A3F50). 0xC8: starts (the reader's +4 callback, then the +8 callback of +0x18), state 0xC9, and goes on as
// 0xC9. 0xC9: reads (the reader +0x1B4's first callback); on 1 the rest is set up (0x207080), state 0xCA. 0xCA: 1.
// 0xCB..0xD0, 0xD2: reads again and returns that. 0xD1 and any other state: an error (code 0x14, the state) through
// the error handler (+0, its first callback). Returns the read result, 1, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2075F0, StepDecoder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const auto read = [&] { return call(rdram, ctx, runtime, g.ld32(g.ld32(dec + 0x1B4u)), {dec}); };

    const uint32_t state = g.ld32(dec + 0x14u);
    const uint32_t index = state - 0xC8u;
    if (index < 11u && index != 9u)
        setReg(ctx, 3, 0x6A3F50u + index * 4u);
    switch (index < 11u ? index : 9u)
    {
    case 0:
        call(rdram, ctx, runtime, g.ld32(g.ld32(dec + 0x1B4u) + 4u), {dec});
        call(rdram, ctx, runtime, g.ld32(g.ld32(dec + 0x18u) + 8u), {dec});
        g.st32(dec + 0x14u, 0xC9u);
        [[fallthrough]];
    case 1: {
        const uint32_t result = read();
        if (result == 1)
        {
            call(rdram, ctx, runtime, 0x207080u, {dec});
            g.st32(dec + 0x14u, 0xCAu);
        }
        return ret(ctx, result);
    }
    case 2:
        return ret(ctx, 1);
    case 9: {
        const uint32_t error = g.ld32(dec);
        g.st32(error + 0x14u, 0x14u);
        g.st32(g.ld32(dec) + 0x18u, g.ld32(dec + 0x14u));
        const uint32_t handler = g.ld32(dec);
        setReg(ctx, 3, handler);
        setReg(ctx, 5, g.ld32(dec));
        call(rdram, ctx, runtime, g.ld32(handler), {dec});
        return ret(ctx, 0);
    }
    default:
        return ret(ctx, read());
    }
}
