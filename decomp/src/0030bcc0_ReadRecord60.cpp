// 0x30BCC0 ReadRecord60 (rec, in): reads one record written by WriteRecord60: tag 0x17 (version 0 or 1 on top), the record's
// typed part (ReadTypedChunk), tag 8 + a 3x4 matrix (spread to 16-byte rows on the stack and given to 0x24B650; in->+4 += 0x34), tag 5
// + three floats (in->+4 += 8 each) and, for version 1, tag 1 + two halves (in->+4 += 6 each; version 0 uses 0 / 0); then sets them with
// 0x2A9C80(rec, matrix), 0x2A9C68 / 0x2A9D58 / 0x2A9DE8(rec, float), rec->+0x58 = first half, 0x2A9C70(rec, second half); in->+4 += 4;
// returns 1, or 0 when a tag or read is wrong
#include "decomp_d.h"

PS2X_DECOMP(0x30BCC0, ReadRecord60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xF0);
    const uint32_t sp = reg(ctx, 29), rec = arg(ctx, 0), in = arg(ctx, 1);
    const uint32_t matrix = sp, raw = sp + 0x40, half1 = sp + 0x70, half2 = sp + 0x72, tag = sp + 0x74, tag8 = sp + 0x78;
    const uint32_t floatA = sp + 0x7C, tagA = sp + 0x80, floatB = sp + 0x84, tagB = sp + 0x88, floatC = sp + 0x8C, tagC = sp + 0x90;
    const uint32_t tagH1 = sp + 0x94, tagH2 = sp + 0x98;
    const auto fail = [&] { ret(ctx, 0); };

    // read a tag word to tagAt; true when it reads and is exactly want
    const auto tagIs = [&](uint32_t tagAt, uint32_t want) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tagAt, 4});
        return reg64(ctx, 2) != 0 && g.ld32(tagAt) == want;
    };
    // the tag, then size bytes to data with reader fn; in->+4 += grow
    const auto part = [&](uint32_t tagAt, uint32_t want, uint32_t data, uint32_t fn, uint32_t size, uint32_t grow) {
        setReg(ctx, 5, tagAt);
        if (!tagIs(tagAt, want))
            return false;
        jal(rdram, ctx, runtime, fn, {g.ld32(in), data, size});
        if (reg64(ctx, 2) == 0)
            return false;
        if (in != 0)
            g.st32(in + 4, g.ld32(in + 4) + grow);
        return true;
    };

    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tag, 4});
    if (reg64(ctx, 2) == 0 || (g.ld32(tag) & 0xFFFF) != 0x17)
        return fail();
    const uint32_t version = g.ld32(tag) >> 16;
    if (version >= 2)
        return fail();
    jal(rdram, ctx, runtime, 0x30A428u, {rec, in});
    if (reg64(ctx, 2) == 0)
        return fail();

    // the matrix: 12 floats read in a row, spread to rows of 16 bytes
    if (!tagIs(tag8, 8))
        return fail();
    jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), raw, 0x30});
    if (reg64(ctx, 2) == 0)
        return fail();
    for (uint32_t row = 0; row < 4; row++)
        for (uint32_t k = 0; k < 3; k++)
            g.st32(matrix + row * 0x10 + k * 4, g.ld32(raw + row * 0xC + k * 4));
    jal(rdram, ctx, runtime, 0x24B650u, {matrix});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 0x34);

    if (!part(tagA, 5, floatA, 0x249EA8u, 4, 8) || !part(tagB, 5, floatB, 0x249EA8u, 4, 8) || !part(tagC, 5, floatC, 0x249EA8u, 4, 8))
        return fail();
    if (version == 0)
    {
        g.st16(half1, 0);
        g.st16(half2, 0);
    }
    else if (!part(tagH1, 1, half1, 0x249E58u, 2, 6) || !part(tagH2, 1, half2, 0x249E58u, 2, 6))
        return fail();

    // hand the values to the record
    jal(rdram, ctx, runtime, 0x2A9C80u, {rec, matrix});
    ctx->f[12] = g.ldf(floatA);
    jal(rdram, ctx, runtime, 0x2A9C68u, {rec});
    ctx->f[12] = g.ldf(floatB);
    jal(rdram, ctx, runtime, 0x2A9D58u, {rec});
    ctx->f[12] = g.ldf(floatC);
    jal(rdram, ctx, runtime, 0x2A9DE8u, {rec});
    g.st16(rec + 0x58, g.ld16(half1));
    jal(rdram, ctx, runtime, 0x2A9C70u, {rec, g.ld16(half2)});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
