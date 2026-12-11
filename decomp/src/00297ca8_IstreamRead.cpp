// 0x297CA8 IstreamRead(stream, buffer, count) (C++ library): istream::read(): a stream in a bad state gets failbit
// (2) and a gcount (+4) of 0; else, once the tied ostream (ios +4) is flushed (0x299680) when the get area is empty,
// reads up to count characters (0x29CE00 sgetn) and stores how many in the gcount, with eof|fail (3) when fewer came.
// Returns the stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297CA8, IstreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), buffer = arg(ctx, 1);
    const uint64_t count = reg64(ctx, 6);
    uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        setReg(ctx, 5, buffer);
        g.st32(stream + 4u, 0);
        return ret(ctx, stream);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
    {
        const uint32_t sb = g.ld32(ios);
        if (g.ld32(sb + 8u) == g.ld32(sb + 4u)) // nothing left to read: flush the tied stream first
            call(rdram, ctx, runtime, 0x299680u, {tie, tie});
    }
    const uint32_t got =
        call(rdram, ctx, runtime, 0x29CE00u, {g.ld32(g.ld32(stream)), buffer, static_cast<uint32_t>(count)});
    g.st32(stream + 4u, got);
    if (sext(got) != count)
    {
        ios = g.ld32(stream);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 3u));
    }
    return ret(ctx, stream);
}
