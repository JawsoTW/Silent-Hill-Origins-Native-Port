// 0x225840 Query225678TypeE(obj, x): 0x225678(0x730FD8, 0xE, obj, 0) with x in t0; returns obj when that gives
// non-zero, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x225840, Query225678TypeE, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 8, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 0xEu, obj, 0});
    return ret(ctx, reg64(ctx, 2) != 0 ? obj : 0u);
}
