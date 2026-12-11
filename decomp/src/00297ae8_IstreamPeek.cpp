// 0x297AE8 IstreamPeek(stream) (C++ library): istream::peek(): -1 for a stream in a bad state (left as it is); else,
// once the tied ostream (ios +4) is flushed (0x299680) when the get area is empty, the next character without taking
// it (from the get area, or after 0x29C9D0 underflow); at the end gets eofbit (1) and returns -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297AE8, IstreamPeek, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    uint32_t ios = g.ld32(stream);
    setReg(ctx, 5, ios);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 6, tie);
    if (tie != 0)
    {
        const uint32_t buffer = g.ld32(ios);
        setReg(ctx, 4, g.ld32(buffer + 4u));
        if (g.ld32(buffer + 8u) == g.ld32(buffer + 4u))
        {
            call(rdram, ctx, runtime, 0x299680u, {tie});
            ios = g.ld32(stream);
            setReg(ctx, 5, ios);
        }
    }
    const uint32_t buffer = g.ld32(ios);
    int32_t c;
    const uint32_t next = g.ld32(buffer + 4u);
    if (next < g.ld32(buffer + 8u))
        c = g.ld8(next);
    else if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x29C9D0u, {buffer})) == -1)
        c = -1;
    else
        c = g.ld8(g.ld32(buffer + 4u));
    if (c == -1)
    {
        ios = g.ld32(stream);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 1u));
    }
    return ret(ctx, static_cast<uint32_t>(c));
}
