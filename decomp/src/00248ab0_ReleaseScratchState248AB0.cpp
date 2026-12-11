// 0x248AB0 ReleaseScratchState248AB0(): when the flag at gp-0x7AE8 is set: 0x24C418(the word at engine globals
// (0x730FC8) + *0x6B4190), clears that word, 0x249750(the word at gp-0x7AE4), then clears gp-0x7AE4 and gp-0x7AE8.
// Returns 1 either way.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x248AB0, ReleaseScratchState248AB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t gp = reg(ctx, 28);
    if (g.ld32(gp - 0x7AE8u) == 0)
        return ret(ctx, 1);
    const uint32_t globals = 0x730FC8u;
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(g.ld32(0x6B4190u) + globals)});
    g.st32(g.ld32(0x6B4190u) + globals, 0);
    call(rdram, ctx, runtime, 0x249750u, {g.ld32(gp - 0x7AE4u)});
    g.st32(gp - 0x7AE4u, 0);
    g.st32(gp - 0x7AE8u, 0);
    return ret(ctx, 1);
}
