// 0x27F3E0 TakePendingAndUpdateWith1(a): calls TakePendingAndUpdate (0x27F0D0) with a and 1; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F3E0, TakePendingAndUpdateWith1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 5, 1);
    call(rdram, ctx, runtime, 0x27F0D0u);
    return ret(ctx, 1);
}
