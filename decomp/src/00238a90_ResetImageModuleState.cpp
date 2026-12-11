// 0x238A90 ResetImageModuleState(): 0x2302C8 CloseResourceBuffer(); clears the four words at 0x735480..0x73548C
// (0x7350C0 + 0x3C0..0x3CC); 0x2465B8(); then clears 0x6B3F20 and gp-0x7BD4 and sets gp-0x7BD0 to 1. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238A90, ResetImageModuleState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2302C8u);
    const uint32_t state = 0x7350C0u;
    setReg(ctx, 2, state);
    g.st32(state + 0x3C0u, 0);
    g.st32(state + 0x3CCu, 0);
    g.st32(state + 0x3C8u, 0);
    g.st32(state + 0x3C4u, 0);
    call(rdram, ctx, runtime, 0x2465B8u);
    const uint32_t gp = reg(ctx, 28);
    g.st32(0x6B3F20u, 0);
    g.st32(gp - 0x7BD0u, 1);
    g.st32(gp - 0x7BD4u, 0);
    setReg(ctx, 1, 0x6B0000u);
    setReg(ctx, 3, 1);
    ret(ctx, 1);
}
