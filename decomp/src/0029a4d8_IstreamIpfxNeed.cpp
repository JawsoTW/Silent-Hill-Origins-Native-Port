// 0x29A4D8 IstreamIpfxNeed(stream, need) (C++ library): istream::ipfx(int need): a stream in a bad state gets failbit
// (2) and returns 0; else the tied ostream (ios +4) is flushed (0x299680) when need is 0 or fewer than need characters
// are waiting; with need 0 and skipws (flags bit 0) white space is skipped (0x2997B0, whose result is returned); else
// returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A4D8, IstreamIpfxNeed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int32_t need = static_cast<int32_t>(arg(ctx, 1));
    const uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, 0);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 5, tie);
    if (tie != 0)
    {
        bool flush = true;
        if (need != 0)
        {
            const uint32_t buffer = g.ld32(ios);
            setReg(ctx, 4, g.ld32(buffer + 4u));
            flush = static_cast<int32_t>(g.ld32(buffer + 8u) - g.ld32(buffer + 4u)) < need;
        }
        if (flush)
            call(rdram, ctx, runtime, 0x299680u, {tie});
    }
    if (need != 0 || (g.ld64(g.ld32(stream) + 0x10u) & 1u) == 0)
        return ret(ctx, 1);
    setReg(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x2997B0u);
    ctx->pc = reg(ctx, 31);
}
