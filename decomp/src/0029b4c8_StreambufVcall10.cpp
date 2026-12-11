// 0x29B4C8 StreambufVcall10(object, ...) (C++ library, an old-g++ virtual call): the virtual table (object+0x50) holds {this
// adjustment (halfword +0x10), function (+0x10+4)}; calls the function with object plus the adjustment and the other
// arguments as given (the adjustment is left in the register the game used for it), returning what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B4C8, StreambufVcall10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t vtable = g.ld32(object + 0x50u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x10u));
    setReg(ctx, 3, vtable);
    setReg(ctx, 6, static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    setReg(ctx, 4, object + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x10u + 4u));
    ctx->pc = reg(ctx, 31);
}
