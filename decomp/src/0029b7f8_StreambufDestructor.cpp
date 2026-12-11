// 0x29B7F8 StreambufDestructor(sb, flags) (C++ library, a streambuf destructor): sets sb's jump table (+0x50) back to
// 0x6AD9B0, runs the base destructor 0x29D0A0(sb, 0), and frees sb (0x2022E0 operator delete) when flags bit 0 is
// set. Returns what the last call returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B7F8, StreambufDestructor, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    setReg(ctx, 2, 0x6AD9B0u);
    g.st32(sb + 0x50u, 0x6AD9B0u);
    call(rdram, ctx, runtime, 0x29D0A0u, {sb, 0});
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {sb});
    ctx->pc = reg(ctx, 31);
}
