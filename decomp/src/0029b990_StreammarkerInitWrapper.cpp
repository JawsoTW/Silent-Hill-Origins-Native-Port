// 0x29B990 StreammarkerInitWrapper(x): calls 0x29D3D8 StreammarkerInit with the same arguments (C++ library). Returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B990, StreammarkerInitWrapper, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x29D3D8u);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
