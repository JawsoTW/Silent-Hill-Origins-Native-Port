// 0x286008 Register225798Type102(): 0x225798(0, 0x102, 0x2856A0, 0x286128); returns 1 unless that gives a negative
// number.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x286008, Register225798Type102, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x225798u, {0, 0x102u, 0x2856A0u, 0x286128u});
    return ret(ctx, static_cast<int64_t>(reg64(ctx, 2)) < 0 ? 0u : 1u);
}
