// 0x297ED0 IstreamExtractChar(stream, out) (C++ library): istream::operator>>(char&): a stream in a bad state gets
// failbit (2); else the tied ostream (ios +4) is flushed (0x299680), white space is skipped with skipws (flags bit 0,
// 0x2997B0; 0 stops), and one character is taken (0x29EEF8): stored in *out, or eof|fail (3) at the end. Returns the
// stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297ED0, IstreamExtractChar, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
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
    const int32_t c = static_cast<int32_t>(call(rdram, ctx, runtime, 0x29EEF8u, {g.ld32(g.ld32(stream))}));
    if (c != -1)
        g.st8(out, static_cast<uint8_t>(c));
    else
    {
        ios = g.ld32(stream);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 3u));
    }
    return ret(ctx, stream);
}
