// 0x29AE78 IstreamGetLine(stream, buffer, size, delimiter) (C++ library): istream::get(char*, int, char): the gcount
// (+4) starts at 0; a size under 1 or a stream in a bad state gets failbit (2); else, once the tied ostream (ios +4)
// is flushed (0x299680) when the get area is empty, reads up to size - 1 characters before the delimiter (0x29E670,
// _IO_getline_info, with the end-of-file report on the stack) into the buffer, the count in the gcount; nothing read
// at the end of the file gives eof|fail (3). The buffer is always 0-terminated after the count (not for size < 1).
// Returns the stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29AE78, IstreamGetLine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: the end-of-file report is at its +0
    const uint32_t stream = arg(ctx, 0), buffer = arg(ctx, 1);
    const int32_t size = static_cast<int32_t>(arg(ctx, 2));
    const int32_t delimiter = static_cast<int8_t>(arg(ctx, 3));
    setReg(ctx, 7, arg(ctx, 3) << 24); // the game's a3 while it works out the delimiter
    g.st32(stream + 4u, 0);
    if (size <= 0)
    {
        const uint32_t ios = g.ld32(stream);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 2u));
        return ret(ctx, stream);
    }
    uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
    else
    {
        const uint32_t tie = g.ld32(ios + 4u);
        setReg(ctx, 5, tie);
        if (tie != 0)
        {
            const uint32_t sb = g.ld32(ios);
            if (g.ld32(sb + 8u) == g.ld32(sb + 4u)) // nothing left to read: flush the tied stream first
                call(rdram, ctx, runtime, 0x299680u, {tie});
        }
        const uint32_t eof = stackFrame.at(0);
        const uint32_t got = call(rdram, ctx, runtime, 0x29E670u,
                                  {g.ld32(g.ld32(stream)), buffer, static_cast<uint32_t>(size - 1),
                                   static_cast<uint32_t>(delimiter), 0xFFFFFFFFu, eof});
        g.st32(stream + 4u, got);
        if (got == 0 && g.ld32(eof) == 0xFFFFFFFFu)
        {
            ios = g.ld32(stream);
            g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 3u));
        }
    }
    setReg(ctx, 6, static_cast<uint32_t>(size - 1));
    g.st8(buffer + g.ld32(stream + 4u), 0);
    return ret(ctx, stream);
}
