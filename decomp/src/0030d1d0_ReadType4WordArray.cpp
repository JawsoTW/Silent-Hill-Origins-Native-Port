// 0x30D1D0 ReadType4WordArray (out, count, stream): reads a type 4 header word (0x249EF8(stream->file, buf, 4)) and a count word that must equal
// count, then count words into out (the game reads them four at a time after the count & 3 odd ones; a count that is
// negative reads one and then on until a read fails); 0 when any read fails or does not match; else stream +4 grows by
// 4 * (count + 2) and 1 is returned
#include "decomp_d.h"

PS2X_DECOMP(0x30D1D0, ReadType4WordArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    uint32_t to = arg(ctx, 0);
    const uint64_t count = reg64(ctx, 5), stream = reg64(ctx, 6);
    const uint32_t streamAt = arg(ctx, 2);
    auto readWord = [&](uint32_t into) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(streamAt), into, 4});
        return reg64(ctx, 2) != 0;
    };
    if (!readWord(frame.at(0)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t tag = g.ld32(frame.at(0));
    if ((tag & 0xFFFF) != 4 || (tag >> 16) != 0 || !readWord(frame.at(4)) || sext(g.ld32(frame.at(4))) != count)
    {
        ret(ctx, 0);
        return;
    }
    if (count != 0)
    {
        const uint64_t first = static_cast<int64_t>(count) > 0 ? (count & 3) : 1;
        for (uint64_t i = 0; i < first; ++i, to += 4)
            if (!readWord(to))
            {
                ret(ctx, 0);
                return;
            }
        for (uint64_t done = first; done < count; done += 4)
            for (int i = 0; i < 4; ++i, to += 4)
                if (!readWord(to))
                {
                    ret(ctx, 0);
                    return;
                }
    }
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4 + (static_cast<uint32_t>(count) + 1) * 4);
    ret(ctx, 1);
}
