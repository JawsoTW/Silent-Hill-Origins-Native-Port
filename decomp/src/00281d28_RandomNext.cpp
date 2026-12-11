// 0x281D28 RandomNext(): the next number of the engine's additive (lagged Fibonacci) random generator (globals at
// 0x730FC8 + the offset at gp - 0x77C0: +0 table start, +4 front, +8 rear, +0x0C table end; seeded by 0x281DF8):
// *front += *rear, both pointers step on one word (wrapping to the start), returns the new *front >> 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281D28, RandomNext, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = g.ld32(reg(ctx, 28) - 0x77C0u) + 0x730FC8u;
    const uint32_t front = g.ld32(state + 4u);
    g.st32(front, g.ld32(front) + g.ld32(g.ld32(state + 8u)));

    const uint32_t s = g.ld32(reg(ctx, 28) - 0x77C0u) + 0x730FC8u;
    setReg(ctx, 5, s);
    const uint32_t f = g.ld32(s + 4u);
    const uint32_t end = g.ld32(s + 0x0Cu);
    const uint32_t value = g.ld32(f) >> 1;
    g.st32(s + 4u, f + 4u);
    if (f + 4u >= end)
    {
        g.st32(s + 8u, g.ld32(s + 8u) + 4u);
        g.st32(s + 4u, g.ld32(s));
    }
    else
    {
        const uint32_t rear = g.ld32(s + 8u) + 4u;
        g.st32(s + 8u, rear);
        if (rear >= end)
            g.st32(s + 8u, g.ld32(s));
    }
    return ret(ctx, value);
}
