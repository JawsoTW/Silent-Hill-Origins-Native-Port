// 0x175228 PlayAt_175228(obj, index): when the sound slot +0x5C + 4 * index is set, plays it at obj's position
// (GetPart40 0x13C330; a stack record {slot word, x, y, z}) through the ref 0x6B42D8 (NotifyAndRelease 0x1FF460 on the
// stack pair {ref, &record}, when not the empty ref 0x701A70 and live); for the indexes 4-8 it first plays the five
// slots +0x6C..+0x7C through the ref 0x6B42E0 the same way.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x175228, PlayAt_175228, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), index = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const uint32_t record = frame.at(0), pair = frame.at(0x10), pair2 = frame.at(0x20);
    const uint32_t slots = obj + 0x5C, offset = index << 2;
    setReg(ctx, 2, index - 4);
    if (g.ld32(slots + offset) == 0)
        return retVoid(ctx);
    // the record {slot word, the position} (copied as an unaligned doubleword and a word, as the game does)
    const auto fill = [&](uint32_t slotWord) {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        const uint32_t word = g.ld32(slotWord);
        g.st32(record, word);
        const uint64_t xy = g.ldu64(pos);
        const uint32_t z = g.ld32(pos + 8);
        g.stu64(record + 4, xy);
        g.st32(record + 0xC, z);
        return z;
    };
    if (index - 4 < 5)
    {
        for (uint32_t k = 0; k < 5; ++k)
        {
            const uint32_t z = fill(obj + 0x6C + k * 4);
            const uint32_t ref = g.ld32(0x6B42E0u);
            setReg(ctx, 5, z);
            setReg(ctx, 4, ref);
            g.st32(pair, ref);
            g.st32(pair + 4, record);
            if (ref == g.ld32(0x701A70u) || g.ld32(ref) == 0)
                continue;
            setReg(ctx, 4, pair);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    const uint32_t z = fill(slots + offset);
    setReg(ctx, 4, z);
    const uint32_t ref = g.ld32(0x6B42D8u);
    g.st32(pair2 + 4, record);
    g.st32(pair2, ref);
    const uint32_t empty = g.ld32(0x701A70u);
    setReg(ctx, 2, empty);
    if (ref == empty)
        return retVoid(ctx);
    setReg(ctx, 2, g.ld32(ref));
    if (g.ld32(ref) == 0)
        return retVoid(ctx);
    setReg(ctx, 4, pair2);
    call(rdram, ctx, runtime, 0x1FF460u);
    retVoid(ctx);
}
