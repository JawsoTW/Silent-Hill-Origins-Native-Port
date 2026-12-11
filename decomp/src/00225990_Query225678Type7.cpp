// 0x225990 Query225678Type7(x): 0x225678(0x730FD8, 7, 0, 0) with x left in t0; returns 1 when it gives non-zero.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x225990, Query225678Type7, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg64(ctx, 8, reg64(ctx, 4));
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 7, 0, 0});
    return ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
