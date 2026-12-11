// 0x30B950 WriteRecord60 (rec, out): writes one 0x60-byte record to the stream out->+0: tag 0x10017, the record's own part
// (0x309DA8(rec, out)), tag 8 + its 3x4 matrix (rows at +0, +0x10, +0x20, +0x30, three floats each; skipped (address 0) when bit 2 of
// the word at rec->+0x5C ->+0x40 is set), tag 5 + the floats at +0x4C, +0x54, +0x50, tag 1 + the halves at +0x58 and +0x5A; out->+4 grows
// 0x34, 8, 8, 8, 6, 6 and 4; returns 1, or 0 when anything fails (each write skipped while out->+0 has no stream)
#include "decomp_d.h"

PS2X_DECOMP(0x30B950, WriteRecord60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = reg(ctx, 29), rec = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t matrix = sp, half1 = sp + 0x30, half2 = sp + 0x32, tag = sp + 0x34, tag8 = sp + 0x38;
    const uint32_t floatA = sp + 0x3C, tagA = sp + 0x40, floatB = sp + 0x44, tagB = sp + 0x48, floatC = sp + 0x4C, tagC = sp + 0x50;
    const uint32_t tagH1 = sp + 0x54, tagH2 = sp + 0x58;
    const auto fail = [&] { ret(ctx, 0); };

    // the tag word, then the data with writer fn; false when one fails; out->+4 += grow
    const auto part = [&](uint32_t tagAt, uint32_t tagValue, uint32_t data, uint32_t fn, uint32_t size, uint32_t grow) {
        g.st32(tagAt, tagValue);
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tagAt, 4});
            if (reg64(ctx, 2) == 0)
                return false;
        }
        setReg(ctx, 5, data);
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, fn, {g.ld32(out), data, size});
            if (reg64(ctx, 2) == 0)
                return false;
        }
        if (out != 0)
            g.st32(out + 4, g.ld32(out + 4) + grow);
        return true;
    };

    g.st32(tag, 0x10017u);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag, 4});
        if (reg64(ctx, 2) == 0)
            return fail();
    }
    const uint32_t m = (g.ld32(g.ld32(rec + 0x5C) + 0x40) & 2) == 0 ? rec : 0;
    g.st32(floatA, g.ld32(rec + 0x4C));
    g.st32(floatB, g.ld32(rec + 0x54));
    g.st32(floatC, g.ld32(rec + 0x50));
    g.st16(half1, g.ld16(rec + 0x58));
    g.st16(half2, g.ld16(rec + 0x5A));
    setReg(ctx, 6, g.ld16(rec + 0x58)); // left in a2
    jal(rdram, ctx, runtime, 0x309DA8u, {rec, out});
    if (reg64(ctx, 2) == 0)
        return fail();

    // tag 8 and the matrix rows (copied to the stack even without a stream; f0 / f1 keep the last two)
    g.st32(tag8, 8);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag8, 4});
        if (reg64(ctx, 2) == 0)
            return fail();
    }
    for (uint32_t row = 0; row < 4; row++)
        for (uint32_t k = 0; k < 3; k++)
            g.st32(matrix + row * 0xC + k * 4, g.ld32(m + row * 0x10 + k * 4));
    ctx->f[1] = g.ldf(m + 0x34);
    ctx->f[0] = g.ldf(m + 0x38);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249D70u, {g.ld32(out), matrix, 0x30});
        if (reg64(ctx, 2) == 0)
            return fail();
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 0x34);

    if (!part(tagA, 5, floatA, 0x249D70u, 4, 8) || !part(tagB, 5, floatB, 0x249D70u, 4, 8) || !part(tagC, 5, floatC, 0x249D70u, 4, 8))
        return fail();
    if (!part(tagH1, 1, half1, 0x249E30u, 2, 6) || !part(tagH2, 1, half2, 0x249E30u, 2, 6))
        return fail();
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4);
    ret(ctx, 1);
}
