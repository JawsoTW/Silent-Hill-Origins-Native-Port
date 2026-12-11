// 0x297A28 SentryGetChar(result, out) (C++ library): istream::get(char&)'s body, working on a {stream, count} pair
// (`result`, the stream's ios at its +0): a stream in a bad state gets failbit (2) and count 0; else, once the tied
// ostream (ios +4) is flushed (0x299680) when the get area is empty, takes one character (0x29EEF8): stored in *out
// with count 1, or eof|fail (3) and count 0 at the end. Returns `result`.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297A28, SentryGetChar, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t result = arg(ctx, 0), out = arg(ctx, 1);
    uint32_t ios = g.ld32(result);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        g.st32(result + 4u, 0);
        return ret(ctx, result);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 5, tie);
    if (tie != 0)
    {
        const uint32_t buffer = g.ld32(ios);
        if (g.ld32(buffer + 8u) == g.ld32(buffer + 4u)) // nothing left to read: flush the tied stream first
            call(rdram, ctx, runtime, 0x299680u, {tie});
    }
    const int32_t c = static_cast<int32_t>(call(rdram, ctx, runtime, 0x29EEF8u, {g.ld32(g.ld32(result))}));
    if (c != -1)
    {
        g.st8(out, static_cast<uint8_t>(c));
        g.st32(result + 4u, 1);
        return ret(ctx, result);
    }
    ios = g.ld32(result);
    g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 3u));
    g.st32(result + 4u, 0);
    return ret(ctx, result);
}
