// 0x2996F8 IstreamSkipWs(stream) (C++ library): the ws manipulator: a stream in a bad state gets failbit (2); else,
// once the tied ostream (ios +4) is flushed (0x299680) when the get area is empty, skips white space (0x2979C0) and
// puts back the first other character (0x29B878 sputbackc), or sets eofbit (1) at the end. Returns the stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2996F8, IstreamSkipWs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, stream);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 5, tie);
    if (tie != 0)
    {
        const uint32_t buffer = g.ld32(ios);
        if (g.ld32(buffer + 8u) == g.ld32(buffer + 4u)) // nothing left to read: flush the tied stream first
            call(rdram, ctx, runtime, 0x299680u, {tie});
    }
    const int32_t c = static_cast<int32_t>(call(rdram, ctx, runtime, 0x2979C0u, {g.ld32(g.ld32(stream))}));
    if (c == -1)
    {
        ios = g.ld32(stream);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 1u));
        return ret(ctx, stream);
    }
    call(rdram, ctx, runtime, 0x29B878u, {g.ld32(g.ld32(stream)), static_cast<uint32_t>(static_cast<int8_t>(c))});
    return ret(ctx, stream);
}
