// 0x238BD0 CloseThreeModules(): calls 0x23B508, 0x23A6D8 and 0x244958 one after the other (each gets the registers
// the one before left) and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238BD0, CloseThreeModules, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x23B508u);
    call(rdram, ctx, runtime, 0x23A6D8u);
    call(rdram, ctx, runtime, 0x244958u);
    ret(ctx, 1);
}
