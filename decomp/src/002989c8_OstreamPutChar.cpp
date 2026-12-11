// 0x2989C8 OstreamPutChar(stream, c) (C++ library): ostream::operator<<(char): nothing for a stream in a bad state;
// else the tied ostream (ios +4) is flushed (0x299680), the character is written (0x29EF40 sputc; failing sets badbit
// 4), and the stream is flushed (0x299960) with unitbuf or stdio (flags 0x6000). Returns the stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2989C8, OstreamPutChar, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int32_t c = static_cast<int8_t>(arg(ctx, 1));
    setReg(ctx, 5, arg(ctx, 1) << 24); // the game's a1 while it works out c
    const uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u, {tie});
    if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x29EF40u, {static_cast<uint32_t>(c), g.ld32(g.ld32(stream))})) == -1)
    {
        const uint32_t now = g.ld32(stream);
        g.st8(now + 0x1Au, static_cast<uint8_t>(g.ld8(now + 0x1Au) | 4u));
    }
    if (g.ld64(g.ld32(stream) + 0x10u) & 0x6000u)
        call(rdram, ctx, runtime, 0x299960u, {stream});
    return ret(ctx, stream);
}
