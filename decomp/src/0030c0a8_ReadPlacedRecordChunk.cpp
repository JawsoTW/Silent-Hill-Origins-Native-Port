// 0x30C0A8 ReadPlacedRecordChunk (obj, in): reads tag 0x18 (version 0), the record at obj->+0 (ReadRecord60), tag 5 + the float at +0x10,
// the sphere at +0x14 (0x309C18), tag 5 + the floats at +0x30, +0x34, +0x38, tag 6 + three floats for +0x3C, tag 3 + the word at +0x48 and
// tag 6 + three floats for +0x4; in->+4 grows 8 per float / word part and 16 per three-float part, then 4; returns 1, or 0 at the first
// wrong tag or failed read
#include "decomp_d.h"

PS2X_DECOMP(0x30C0A8, ReadPlacedRecordChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    const auto fail = [&] { ret(ctx, 0); };
    const auto grow = [&](uint32_t by) {
        if (in != 0)
            g.st32(in + 4, g.ld32(in + 4) + by);
    };
    // read a tag word to tagAt; true when it reads and is exactly want
    const auto tagIs = [&](uint32_t tagAt, uint32_t want) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tagAt, 4});
        return reg64(ctx, 2) != 0 && g.ld32(tagAt) == want;
    };
    // the tag, then size bytes to data with reader fn
    const auto part = [&](uint32_t tagAt, uint32_t want, uint32_t data, uint32_t fn, uint32_t size) {
        if (!tagIs(tagAt, want))
            return false;
        jal(rdram, ctx, runtime, fn, {g.ld32(in), data, size});
        return reg64(ctx, 2) != 0;
    };
    // tag 6 and three floats through the stack buffer buf into to (f0 / f1 keep what was loaded last)
    const auto vector = [&](uint32_t tagAt, uint32_t buf, uint32_t to) {
        if (!tagIs(tagAt, 6))
            return false;
        jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), buf, 0xC});
        ctx->f[0] = g.ldf(buf);
        if (reg64(ctx, 2) == 0)
            return false;
        ctx->f[1] = g.ldf(buf + 4);
        g.st32(to, g.ld32(buf));
        g.st32(to + 4, g.ld32(buf + 4));
        ctx->f[0] = g.ldf(buf + 8);
        g.st32(to + 8, g.ld32(buf + 8));
        grow(0x10);
        return true;
    };

    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x20, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x20) != 0x18)
        return fail();
    jal(rdram, ctx, runtime, 0x30BCC0u, {g.ld32(obj), in});
    if (reg64(ctx, 2) == 0)
        return fail();
    if (!part(sp + 0x24, 5, obj + 0x10, 0x249EA8u, 4))
        return fail();
    grow(8);
    jal(rdram, ctx, runtime, 0x309C18u, {obj + 0x14, in});
    if (reg64(ctx, 2) == 0)
        return fail();
    for (uint32_t k = 0; k < 3; k++)
    {
        if (!part(sp + 0x28 + k * 4, 5, obj + 0x30 + k * 4, 0x249EA8u, 4))
            return fail();
        grow(8);
    }
    if (!vector(sp + 0x34, sp, obj + 0x3C))
        return fail();
    if (!part(sp + 0x38, 3, obj + 0x48, 0x249EF8u, 4))
        return fail();
    grow(8);
    if (!vector(sp + 0x3C, sp + 0x10, obj + 4))
        return fail();
    grow(4);
    ret(ctx, 1);
}
