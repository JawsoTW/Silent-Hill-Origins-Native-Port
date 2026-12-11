// 0x29A458 IstreamIpfx(stream) (C++ library): istream's input prefix. A stream in a bad state gets failbit (2) and
// returns 0; else the tied ostream (ios +4) is flushed (0x299680), and with skipws (flags bit 0) white space is skipped
// (0x2997B0, whose result is returned); else returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A458, IstreamIpfx, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    uint32_t ios = g.ld32(stream);
    setReg(ctx, 5, ios);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, 0);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
    {
        call(rdram, ctx, runtime, 0x299680u, {tie});
        ios = g.ld32(stream);
        setReg(ctx, 5, ios);
    }
    if ((g.ld64(ios + 0x10u) & 1u) == 0)
        return ret(ctx, 1);
    setReg(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x2997B0u);
    ctx->pc = reg(ctx, 31);
}
