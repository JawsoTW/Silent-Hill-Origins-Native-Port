// 0x29EEF8 StreambufSbumpc(sb) (C++ library, std::streambuf::sbumpc()): if a character is left in the get area
// (gptr +4 below egptr +8), returns it (unsigned) and moves gptr on by one; otherwise returns 0x29CAA0 uflow(sb).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29EEF8, StreambufSbumpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t gptr = g.ld32(sb + 4u), egptr = g.ld32(sb + 8u);
    setReg(ctx, 3, gptr);
    if (gptr < egptr)
    {
        const uint8_t c = g.ld8(gptr);
        g.st32(sb + 4u, gptr + 1u);
        return ret(ctx, c);
    }
    setReg(ctx, 2, gptr + 1u);
    call(rdram, ctx, runtime, 0x29CAA0u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as uflow left it
}
