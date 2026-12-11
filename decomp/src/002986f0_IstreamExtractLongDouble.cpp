// 0x2986F0 IstreamExtractLongDouble(stream, out) (C++ library): istream::operator>>(long double&) (8 bytes on the EE): a stream in a bad state gets failbit (2);
// else the tied ostream (ios +4) is flushed (0x299680), white space is skipped with skipws (flags bit 0, 0x2997B0;
// 0 stops), and the number is scanned with 0x29B1E0(stream, "%lg", a stack temporary, then copied to *out). Returns the stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2986F0, IstreamExtractLongDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the number is scanned to its +0
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, stream);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
    {
        call(rdram, ctx, runtime, 0x299680u, {tie});
        ios = g.ld32(stream);
    }
    if (g.ld64(ios + 0x10u) & 1u)
    {
        setReg(ctx, 4, stream);
        if (call(rdram, ctx, runtime, 0x2997B0u) == 0)
            return ret(ctx, stream);
    }
    const uint32_t value = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x29B1E0u, {stream, 0x6AD7E8u, value});
    g.st64(out, g.ld64(value));
    return ret(ctx, stream);
}
