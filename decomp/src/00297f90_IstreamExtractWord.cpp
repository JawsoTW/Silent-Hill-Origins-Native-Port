// 0x297F90 IstreamExtractWord(istream, buffer) (libio, istream >> char*): takes the width (ios +8) as the limit and
// clears it. When the state (ios +0x1A) is already set, adds failbit (2). Else flushes the tie (0x299680) and skips
// white space when skipws is set (0x2997B0; 0 = stop). Then reads characters from the streambuf (0x29EEF8 sbumpc)
// into the buffer until white space (ctype table 0x6B11D1, bit 8) or the limit (a width of 1 means no more room),
// where the character is put back (0x29B878), or the end of the input, which adds eofbit (1). Nothing read adds
// failbit. The buffer always ends with a 0. Returns the istream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297F90, IstreamExtractWord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kCtype = 0x6B11D1u; // the character classes, indexed by c (EOF -1 at the table's start)
    const uint32_t stream = arg(ctx, 0), start = arg(ctx, 1);
    auto addState = [&](uint8_t bit) {
        const uint32_t ios = g.ld32(stream);
        g.st8(ios + 0x1Au, g.ld8(ios + 0x1Au) | bit);
    };
    uint32_t ios = g.ld32(stream);
    uint32_t room = g.ld32(ios + 8u);
    g.st32(ios + 8u, 0);
    uint32_t out = start;
    bool go;
    if (g.ld8(ios + 0x1Au) != 0)
    {
        addState(2);
        go = false;
    }
    else
    {
        const uint32_t tie = g.ld32(ios + 4u);
        if (tie != 0)
        {
            call(rdram, ctx, runtime, 0x299680u, {tie});
            ios = g.ld32(stream);
        }
        go = true;
        if (g.ld64(ios + 0x10u) & 1u)
            go = call(rdram, ctx, runtime, 0x2997B0u, {stream}) != 0;
    }
    if (!go)
    {
        g.st8(out, 0);
        return ret(ctx, stream);
    }
    const uint32_t sb = g.ld32(g.ld32(stream));
    uint32_t previous = 0;
    for (bool first = true;; first = false)
    {
        if (!first)
            setReg(ctx, 5, previous); // the game leaves the last character in a1
        const uint32_t c = call(rdram, ctx, runtime, 0x29EEF8u, {sb});
        previous = c;
        if (static_cast<int32_t>(c) == -1)
        {
            addState(1);
            break;
        }
        if ((g.ld8(c + kCtype) & 8u) != 0 || room == 1u)
        {
            call(rdram, ctx, runtime, 0x29B878u, {sb, static_cast<uint32_t>(static_cast<int8_t>(c))});
            break;
        }
        g.st8(out, static_cast<uint8_t>(c));
        --room;
        ++out;
    }
    if (out == start)
        addState(2);
    g.st8(out, 0);
    return ret(ctx, stream);
}
