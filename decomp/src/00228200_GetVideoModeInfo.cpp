// 0x228200 GetVideoModeInfo(mode, width, height, depth, flags, bytes): fills a 0x40-byte stack block with the
// device's standard function 9 (0x731034) as fn(&block, mode, width). If that worked, stores block +0xC / +0x10 /
// +0x14 at *width / *height / *depth and the halfword built from bytes +0x23 (high) and +0x20 (low) at *bytes (the
// sixth argument, t1); returns mode. Else 0. (The fifth argument, t0, is where +0x14 goes; see the code.)
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x228200, GetVideoModeInfo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0);
    const uint64_t mode = reg64(ctx, 4);
    const uint32_t width = arg(ctx, 1), height = arg(ctx, 2), depth = arg(ctx, 3);
    const uint32_t out4 = arg(ctx, 4), out5 = arg(ctx, 5);
    const uint32_t block = stackFrame.at(0);
    call(rdram, ctx, runtime, g.ld32(rw_engine::stdFunc(9)), {block, static_cast<uint32_t>(mode), width});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t hi = g.ld8(block + 0x23);
    setReg(ctx, 3, hi);
    if (ok == 0)
        return ret(ctx, 0);
    const uint32_t a = g.ld32(block + 0xC), b = g.ld32(block + 0x10);
    g.st32(out5, (hi << 8) | g.ld8(block + 0x20));
    g.st32(height, a);
    const uint32_t c = g.ld32(block + 0x14);
    g.st32(depth, b);
    g.st32(out4, c);
    setReg(ctx, 3, c);
    setReg(ctx, 4, g.ld8(block + 0x20));
    setReg(ctx, 5, a);
    setReg(ctx, 6, b);
    setReg64(ctx, 2, mode);
    ctx->pc = reg(ctx, 31);
}
