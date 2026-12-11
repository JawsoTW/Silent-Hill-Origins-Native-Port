// 0x2993C8 OstreamPutStreambuf(stream, source) (C++ library): ostream::operator<<(streambuf*): nothing for a stream
// in a bad state; else the tied ostream (ios +4) is flushed (0x299680), then the source is copied 0x400 bytes at a
// time (0x29CE00 sgetn into a stack buffer, the stream's xsputn: vtable +0x50, slot +0x34) until it gives nothing;
// a short write sets badbit (4). Flushes the stream (0x299960) with unitbuf or stdio (flags 0x6000); returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2993C8, OstreamPutStreambuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x450); // the game's stack frame: the copy buffer is at its +0
    const uint32_t stream = arg(ctx, 0), source = arg(ctx, 1);
    const uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u, {tie});
    const uint32_t target = g.ld32(g.ld32(stream));
    const uint32_t chunk = stackFrame.at(0);
    for (;;)
    {
        call(rdram, ctx, runtime, 0x29CE00u, {source, chunk, 0x400u});
        const uint64_t got = reg64(ctx, 2); // the game keeps and compares all 64 bits
        if (got == 0)
            break;
        setReg64(ctx, 6, got);
        call(rdram, ctx, runtime, g.ld32(g.ld32(target + 0x50u) + 0x34u), {target, chunk});
        if (reg64(ctx, 2) != got)
        {
            const uint32_t now = g.ld32(stream);
            g.st8(now + 0x1Au, static_cast<uint8_t>(g.ld8(now + 0x1Au) | 4u));
            break;
        }
    }
    if (g.ld64(g.ld32(stream) + 0x10u) & 0x6000u)
        call(rdram, ctx, runtime, 0x299960u, {stream});
    return ret(ctx, stream);
}
