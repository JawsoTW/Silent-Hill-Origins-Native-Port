// 0x30B1F0 WriteIndexRecordChunk (obj, out): writes tag 0x1D; gets a word list (n = 0x2D1870(obj, &words)) and a record list
// (m = 0x2D2698(obj, &records)); writes size 3 + n, size 3 + m, then tag 4, n and the n words (out->+4 grows 8, 8, 4n + 8); frees the
// word list (hook 0x7310D4) and writes each 0x60-byte record (0x30B950); out->+4 += 4; returns 1, or 0 when a write fails (each write
// skipped while out->+0 has no stream)
#include "decomp_d.h"

PS2X_DECOMP(0x30B1F0, WriteIndexRecordChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t tag = sp, words = sp + 4, records = sp + 8, wordCount = sp + 0xC, size1 = sp + 0x10, recordCount = sp + 0x14;
    const uint32_t size2 = sp + 0x18, tag4 = sp + 0x1C, n = sp + 0x20;

    // write the word at p; false when the write failed (with a stream); a1 = p is left even without a stream
    const auto put = [&](uint32_t p) {
        setReg(ctx, 5, p);
        if (g.ld32(out) == 0)
            return true;
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), p, 4});
        return reg64(ctx, 2) != 0 || g.ld32(out) == 0;
    };
    const auto fail = [&] { ret(ctx, 0); };

    g.st32(tag, 0x1D);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag, 4});
        if (reg64(ctx, 2) == 0)
            return fail();
    }
    g.st32(wordCount, jal(rdram, ctx, runtime, 0x2D1870u, {obj, words}));
    g.st32(recordCount, jal(rdram, ctx, runtime, 0x2D2698u, {obj, records}));

    // size 3 and the word count, size 3 and the record count
    g.st32(size1, 3);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), size1, 4});
        if (reg64(ctx, 2) == 0 || !put(wordCount))
            return fail();
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 8);
    g.st32(size2, 3);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), size2, 4});
        if (reg64(ctx, 2) == 0 || !put(recordCount))
            return fail();
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 8);

    // tag 4, the count again and the words
    const uint32_t list = g.ld32(words);
    g.st32(n, g.ld32(wordCount));
    g.st32(tag4, 4);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag4, 4});
        if (reg64(ctx, 2) == 0 || !put(n))
            return fail();
    }
    for (uint32_t i = 0; i < g.ld32(n); i++)
        if (!put(list + i * 4))
            return fail();
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4 + (g.ld32(n) + 1) * 4);

    // free the words, write the records
    jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {g.ld32(words)});
    for (uint32_t i = 0; i < g.ld32(recordCount); i++)
    {
        jal(rdram, ctx, runtime, 0x30B950u, {g.ld32(records) + i * 0x60, out});
        if (reg64(ctx, 2) == 0)
            return fail();
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4);
    ret(ctx, 1);
}
