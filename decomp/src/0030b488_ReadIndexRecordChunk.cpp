// 0x30B488 ReadIndexRecordChunk (obj, in): reads tag 0x1D, size 3 + a word count n, size 3 + a record count m (in->+4 += 8 each),
// then tag 4, n again and the n words (into alloc hook 0x7310D0(4n, 0x30900); in->+4 += 4n + 8) and the m 0x60-byte records (into
// 0x2B4AD0(m * 0x60, 16, 0x30900), each with 0x30BCC0); gives them to 0x2D1D10(obj, records, words): when that returns n it frees the
// words (hook 0x7310D4), in->+4 += 4 and returns 1; else 0 (also 0 when a tag, size or read is wrong; nothing is freed then)
#include "decomp_d.h"

PS2X_DECOMP(0x30B488, ReadIndexRecordChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    const uint32_t tag = sp, wordCount = sp + 4, size1 = sp + 8, recordCount = sp + 0xC, size2 = sp + 0x10, tag4 = sp + 0x14;
    const uint32_t n2 = sp + 0x18;

    // read a word to p; false when the read failed
    const auto get = [&](uint32_t p) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), p, 4});
        return reg64(ctx, 2) != 0;
    };
    const auto fail = [&] { ret(ctx, 0); };

    // the head: tag 0x1D, size 3 + word count, size 3 + record count
    if (!get(tag) || g.ld32(tag) != 0x1D)
        return fail();
    if (!get(size1) || g.ld32(size1) != 3)
        return fail();
    setReg(ctx, 5, wordCount);
    if (!get(wordCount))
        return fail();
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 8);
    if (!get(size2) || g.ld32(size2) != 3)
        return fail();
    setReg(ctx, 5, recordCount);
    if (!get(recordCount))
        return fail();
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 8);

    // tag 4, the count again (must be the same) and the words
    const uint32_t words = jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {g.ld32(wordCount) << 2, 0x30900u});
    const uint32_t n = g.ld32(wordCount);
    if (!get(tag4) || g.ld32(tag4) != 4)
        return fail();
    setReg(ctx, 5, n2);
    if (!get(n2) || g.ld32(n2) != n)
        return fail();
    if (n != 0)
    {
        // the game reads n & 3 words first (1 when n is "negative"), then four at a time
        const uint32_t lead = static_cast<int32_t>(n) <= 0 ? 1 : n & 3;
        uint32_t i = 0;
        for (; i < lead; i++)
            if (!get(words + i * 4))
                return fail();
        if (lead == 0 || i < n)
            do
            {
                for (uint32_t k = 0; k < 4; k++)
                    if (!get(words + (i + k) * 4))
                        return fail();
                i += 4;
            } while (i < n);
    }
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4 + (n + 1) * 4);

    // the records
    const uint32_t records = jal(rdram, ctx, runtime, 0x2B4AD0u, {g.ld32(recordCount) * 0x60, 0x10, 0x30900u});
    for (uint32_t i = 0; i < g.ld32(recordCount); i++)
    {
        jal(rdram, ctx, runtime, 0x30BCC0u, {records + i * 0x60, in});
        if (reg64(ctx, 2) == 0)
            return fail();
    }

    // hand them over; the words are freed only when all were taken
    if (jal(rdram, ctx, runtime, 0x2D1D10u, {obj, records, words}) != g.ld32(wordCount))
        return fail();
    jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {words});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
