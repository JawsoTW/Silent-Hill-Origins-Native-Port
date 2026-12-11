// 0x29F508 SeekWrapper2A3780(a, b, n) (C++ library): calls 0x2A3780 with n made a proper 32-bit value and returns its result
// zero-extended from 32 bits.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F508, SeekWrapper2A3780, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 6, reg(ctx, 6));
    call(rdram, ctx, runtime, 0x2A3780u);
    setReg64(ctx, 2, reg(ctx, 2));
    ctx->pc = reg(ctx, 31);
}
