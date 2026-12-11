// 0x258CA8 StreamWriteStringTable258CA8(table, filter, stream, map): writes a table to the stream (0x249E08): a
// 12-byte header (+0 word, +4 count as a halfword widened to a word, +8 word), then for each of the count entries at
// table+0x10 (12 bytes: +0 halfword text, +4 length, +8 key) an 8-byte record {length, 0x258380(map, key), negative
// made 0}. When 0x258C50(filter) says so, the text follows as one word per halfword, at most 256 at a time.
// Returns the stream, or NULL when a write fails.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x258CA8, StreamWriteStringTable258CA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), filter = arg(ctx, 1), stream = arg(ctx, 2), map = arg(ctx, 3);
    Frame frame(ctx, 0x4D0);
    // the game's own frame holds what its prologue saved (the writes get pointers into it)
    const int saved[] = {16, 22, 17, 18, 19, 20, 21, 23, 30};
    const uint32_t at[] = {0x4C0, 0x460, 0x4B0, 0x4A0, 0x490, 0x480, 0x470, 0x450, 0x440};
    for (int i = 0; i < 9; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x430), reg64(ctx, 31));
    g.st32(frame.at(0x420), filter);
    g.st32(frame.at(0x424), map);
    const uint32_t header = frame.at(0), record = frame.at(0x10), text = frame.at(0x20);
    const uint32_t word8 = g.ld32(table + 8u);
    g.st32(header, g.ld32(table));
    g.st32(header + 4u, g.ld16(table + 4u));
    g.st32(header + 8u, word8);
    setReg(ctx, 7, word8);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, header, 12u}) == 0)
        return ret(ctx, 0);
    uint32_t a2 = 12; // what a2 still holds when 0x258380 is called
    uint32_t entry = table + 0x10u;
    for (uint32_t left = g.ld16(table + 4u); left != 0; --left, entry += 12u)
    {
        g.st32(record, g.ld32(entry + 4u));
        setReg(ctx, 6, a2);
        const int32_t id = static_cast<int32_t>(call(rdram, ctx, runtime, 0x258380u, {g.ld32(frame.at(0x424)), g.ld32(entry + 8u)}));
        g.st32(record + 4u, id < 0 ? 0u : static_cast<uint32_t>(id));
        if (call(rdram, ctx, runtime, 0x249E08u, {stream, record, 8u}) == 0)
            return ret(ctx, 0);
        a2 = 8;
        if (call(rdram, ctx, runtime, 0x258C50u, {g.ld32(frame.at(0x420))}) == 0)
            continue;
        uint32_t length = g.ld32(entry + 4u);
        uint32_t chars = g.ld32(entry);
        while (length != 0)
        {
            const uint32_t chunk = length < 0x101u ? length : 0x100u;
            for (uint32_t i = 0; i < chunk; ++i, chars += 2u)
                g.st32(text + 4u * i, g.ld16(chars));
            a2 = chunk << 2;
            if (call(rdram, ctx, runtime, 0x249E08u, {stream, text, a2}) == 0)
                return ret(ctx, 0);
            length -= chunk;
        }
    }
    return ret(ctx, stream);
}
