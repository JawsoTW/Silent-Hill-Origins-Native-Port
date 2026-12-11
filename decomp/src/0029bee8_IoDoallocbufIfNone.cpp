// 0x29BEE8 IoDoallocbufIfNone(fp) (C++ library): gives the stream a buffer (0x29B7A0 _IO_doallocbuf) unless it
// already has one (+0x1C).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BEE8, IoDoallocbufIfNone, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 2, g.ld32(arg(ctx, 0) + 0x1Cu));
    if (reg64(ctx, 2) == 0)
        call(rdram, ctx, runtime, 0x29B7A0u);
    ctx->pc = reg(ctx, 31);
}
