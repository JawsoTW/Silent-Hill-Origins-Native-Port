// 0x30C888 ReadShapeChunk (obj, in): reads tag 0x1B, then in order: tag 3 + the word at +0x3C, tag 6 + three floats for +0x14, tag 7 +
// four floats for +0x4, tag 6 + three for +0x30, tag 7 + four for +0x20, tag 3 + word +0x40, the part at +0x44 (0x30C480), tag 3 + word
// +0x54, 0x30C480(+0x58), the parts at +0x68 / +0x80 / +0x74 (0x30C6C0), tag 3 + word +0x8C and 0x30C6C0 parts at +0x90 / +0xA8 / +0x9C;
// in->+4 grows 8 per word, 16 / 20 per three / four floats and 4 at the end; returns 1, or 0 at the first wrong tag or failed read
#include "decomp_d.h"

PS2X_DECOMP(0x30C888, ReadShapeChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    const auto fail = [&] { ret(ctx, 0); };
    const auto grow = [&](uint32_t by) {
        if (in != 0)
            g.st32(in + 4, g.ld32(in + 4) + by);
    };
    const auto tagIs = [&](uint32_t tagAt, uint32_t want) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tagAt, 4});
        return reg64(ctx, 2) != 0 && g.ld32(tagAt) == want;
    };
    // tag 3 and one word read into to
    const auto word = [&](uint32_t tagAt, uint32_t to) {
        if (!tagIs(tagAt, 3))
            return false;
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), to, 4});
        if (reg64(ctx, 2) == 0)
            return false;
        grow(8);
        return true;
    };
    // tag 6 / 7 and three / four floats through the stack buffer buf into to (f0 / f1 keep what was loaded last)
    const auto floats = [&](uint32_t tagAt, uint32_t count, uint32_t buf, uint32_t to) {
        if (!tagIs(tagAt, count + 3))
            return false;
        jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), buf, count * 4});
        ctx->f[0] = g.ldf(buf);
        if (reg64(ctx, 2) == 0)
            return false;
        for (uint32_t k = 0; k < count; k++)
        {
            ctx->f[k & 1] = g.ldf(buf + k * 4);
            g.st32(to + k * 4, g.ld32(buf + k * 4));
        }
        grow(count * 4 + 4);
        return true;
    };
    // a sub-part read by fn(at, in)
    const auto sub = [&](uint32_t fn, uint32_t at) {
        jal(rdram, ctx, runtime, fn, {at, in});
        return reg64(ctx, 2) != 0;
    };

    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x40, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x40) != 0x1B)
        return fail();
    if (!word(sp + 0x44, obj + 0x3C) || !floats(sp + 0x48, 3, sp, obj + 0x14) || !floats(sp + 0x4C, 4, sp + 0x10, obj + 4) ||
        !floats(sp + 0x50, 3, sp + 0x20, obj + 0x30) || !floats(sp + 0x54, 4, sp + 0x30, obj + 0x20) || !word(sp + 0x58, obj + 0x40))
        return fail();
    if (!sub(0x30C480u, obj + 0x44) || !word(sp + 0x5C, obj + 0x54) || !sub(0x30C480u, obj + 0x58))
        return fail();
    if (!sub(0x30C6C0u, obj + 0x68) || !sub(0x30C6C0u, obj + 0x80) || !sub(0x30C6C0u, obj + 0x74) || !word(sp + 0x60, obj + 0x8C))
        return fail();
    if (!sub(0x30C6C0u, obj + 0x90) || !sub(0x30C6C0u, obj + 0xA8) || !sub(0x30C6C0u, obj + 0x9C))
        return fail();
    grow(4);
    ret(ctx, 1);
}
