// 0x19C5A8 OpenStream_19C5A8(obj, x): sets up the stream info at +0x58 (+0x58 = x, +0x5C = 1, +0x60 .. +0x6C = 0,
// +0x70 = 8, +0x74 = 4, +0x78 = 1), opens it: +0x50 = Send70E400 (0x2E9B80)(Global6F8A64 (0x1D9908)(), 0, 0, 0, 0),
// then SetStreamInfo2E9C80 (0x2E9C80)(that, obj + 0x58)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19C5A8, OpenStream_19C5A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x64, 0);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x60, 0);
    g.st32(obj + 0x6C, 0);
    g.st32(obj + 0x70, 8);
    g.st32(obj + 0x58, arg(ctx, 1));
    g.st32(obj + 0x78, 1);
    g.st32(obj + 0x5C, 1);
    g.st32(obj + 0x74, 4);
    setReg(ctx, 4, 1);
    call(rdram, ctx, runtime, 0x1D9908u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x2E9B80u);
    const uint64_t stream = reg64(ctx, 2);
    g.st32(obj + 0x50, static_cast<uint32_t>(stream));
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, obj + 0x58);
    call(rdram, ctx, runtime, 0x2E9C80u);
    retVoid(ctx);
}
