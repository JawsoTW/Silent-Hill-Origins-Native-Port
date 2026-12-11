// 0x29EF40 StreambufSputc(c, sb): stores c at the put pointer (+0x14) when it is below the end (+0x18) and returns
// c & 0xFF; else 0x29C808 overflow(sb, c & 0xFF).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29EF40, StreambufSputc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t c = reg64(ctx, 4);
    const uint32_t sb = arg(ctx, 1);
    const uint32_t put = g.ld32(sb + 0x14u);
    setReg64(ctx, 6, c);
    setReg(ctx, 3, put);
    if (put < g.ld32(sb + 0x18u))
    {
        g.st8(put, static_cast<uint8_t>(c));
        g.st32(sb + 0x14u, put + 1u);
        return ret(ctx, static_cast<uint32_t>(c & 0xFFu));
    }
    setReg(ctx, 4, sb);
    setReg(ctx, 5, static_cast<uint32_t>(c & 0xFFu));
    call(rdram, ctx, runtime, 0x29C808u);
    ctx->pc = reg(ctx, 31);
}
