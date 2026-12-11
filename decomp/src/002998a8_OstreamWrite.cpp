// 0x2998A8 OstreamWrite(stream, data, count) (C++ library): ostream::write(): nothing for a stream in a bad state;
// else the tied ostream (ios +4) is flushed (0x299680), the bytes go out through the streambuf's xsputn (vtable +0x50,
// slot +0x34), with failbit (2) when fewer went, and the stream is flushed (0x299960) with unitbuf or stdio (flags
// 0x6000). Returns the stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2998A8, OstreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), data = arg(ctx, 1);
    const uint64_t count = reg64(ctx, 6);
    const uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u, {tie});
    const uint32_t buffer = g.ld32(g.ld32(stream));
    setReg(ctx, 4, buffer);
    setReg(ctx, 5, data);
    setReg64(ctx, 6, count);
    call(rdram, ctx, runtime, g.ld32(g.ld32(buffer + 0x50u) + 0x34u));
    if (reg64(ctx, 2) != count) // the game compares all 64 bits of v0 with the count
    {
        const uint32_t now = g.ld32(stream);
        g.st8(now + 0x1Au, static_cast<uint8_t>(g.ld8(now + 0x1Au) | 2u));
    }
    if (g.ld64(g.ld32(stream) + 0x10u) & 0x6000u)
        call(rdram, ctx, runtime, 0x299960u, {stream});
    return ret(ctx, stream);
}
