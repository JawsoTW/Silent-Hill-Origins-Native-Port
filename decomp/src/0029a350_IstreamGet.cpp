// 0x29A350 IstreamGet(stream) (C++ library): istream::get(): a stream in a bad state gets failbit (2) and gives -1;
// else, once the tied ostream (ios +4) is flushed (0x299680) when the get area is empty, takes one character
// (0x29EEF8) and returns it, setting eofbit (1) when it is -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A350, IstreamGet, ps2x_decomp::Calls)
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
        return ret(ctx, 0xFFFFFFFFu);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 5, tie);
    if (tie != 0)
    {
        const uint32_t buffer = g.ld32(ios);
        if (g.ld32(buffer + 8u) == g.ld32(buffer + 4u)) // nothing left to read: flush the tied stream first
            call(rdram, ctx, runtime, 0x299680u, {tie});
    }
    const int32_t c = static_cast<int32_t>(call(rdram, ctx, runtime, 0x29EEF8u, {g.ld32(g.ld32(stream))}));
    if (c == -1)
    {
        ios = g.ld32(stream);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 1u));
    }
    return ret(ctx, static_cast<uint32_t>(c));
}
