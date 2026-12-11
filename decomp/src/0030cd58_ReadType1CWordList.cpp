// 0x30CD58 ReadType1CWordList (out, stream): a type 0x1C header word (0x249EF8(stream->file, buf, 4)), two type 3 headers each with a word a, b
// (stream +4 grows by 8 each); the list object 0x2B49A8(a, b) (0 when that fails); a type 4 header and a count that
// must equal the list's (+8); then that many words into the list's +0xC; 0 when a read fails or a header does not match;
// else *out = list, stream +4 grows by 4 + (count + 1) * 4 and 4 more, and 1 is returned
#include "decomp_d.h"

PS2X_DECOMP(0x30CD58, ReadType1CWordList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t outAt = arg(ctx, 0), streamAt = arg(ctx, 1);
    const uint64_t stream = reg64(ctx, 5);
    auto read = [&](uint32_t to) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(streamAt), to, 4});
        return reg64(ctx, 2) != 0;
    };
    auto readTag = [&](uint32_t into, uint32_t type) {
        if (!read(into))
            return false;
        const uint32_t tag = g.ld32(into);
        return (tag & 0xFFFF) == type && (tag >> 16) == 0;
    };
    auto readWord = [&](uint32_t tagAt, uint32_t to) {
        if (!readTag(tagAt, 3) || !read(to))
            return false;
        if (stream != 0)
            g.st32(streamAt + 4, g.ld32(streamAt + 4) + 8);
        return true;
    };
    if (!readTag(frame.at(0), 0x1C) || !readWord(frame.at(8), frame.at(4)) || !readWord(frame.at(0x10), frame.at(0xC)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t list = jal(rdram, ctx, runtime, 0x2B49A8u, {g.ld32(frame.at(4)), g.ld32(frame.at(0xC))});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t count = g.ld32(list + 8);
    if (!readTag(frame.at(0x14), 4) || !read(frame.at(0x18)) || g.ld32(frame.at(0x18)) != count)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t i = 0; i < count; ++i) // the game reads them four at a time
        if (!read(list + 0xC + i * 4))
        {
            ret(ctx, 0);
            return;
        }
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4 + (count + 1) * 4);
    g.st32(outAt, list);
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4);
    ret(ctx, 1);
}
