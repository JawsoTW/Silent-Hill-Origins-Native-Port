// 0x30AFB8 ReadRecordListChunk (&result, in): reads tag 0x15 (version 0 or 1 in the top half), size 3 and a record count from the stream
// in->+0 (in->+4 += 8), makes the list (0x2D6758(count)) and reads each record (0x30BCC0(Record60At(list, i), in)); version 1 then reads
// tag 5 + the float at list+0x40 (in->+4 += 8), tag 6 + three floats for list+0x44 (in->+4 += 16) and the sphere at list+0x50
// (0x309C18; each part skipped when its tag is wrong or a read fails); then 0x2D6500(list), *result = list, in->+4 += 4 and 1; 0 when the
// head is wrong or a record fails (the list is left made)
#include "decomp_d.h"

PS2X_DECOMP(0x30AFB8, ReadRecordListChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = reg(ctx, 29), result = arg(ctx, 0), in = arg(ctx, 1);
    const uint32_t tag = sp + 0x10, count = sp + 0x14, size = sp + 0x18, tag5 = sp + 0x1C, tag6 = sp + 0x20;

    // the head: tag 0x15 with version 0 / 1, size 3, the count
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tag, 4});
    if (reg64(ctx, 2) == 0 || (g.ld32(tag) & 0xFFFF) != 0x15)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t version = g.ld32(tag) >> 16;
    if (version >= 2)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), size, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(size) != 3)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), count, 4});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 8);

    // the list and its records
    jal(rdram, ctx, runtime, 0x2D6758u, {g.ld32(count)});
    const uint32_t list = reg(ctx, 2);
    for (uint32_t i = 0; i < g.ld32(count); i++)
    {
        jal(rdram, ctx, runtime, 0x2D69A8u, {list, i});
        jal(rdram, ctx, runtime, 0x30BCC0u, {reg(ctx, 2), in});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }

    if (version != 0)
    {
        // tag 5: one float
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tag5, 4});
        if (reg64(ctx, 2) != 0 && g.ld32(tag5) == 5)
        {
            jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), list + 0x40, 4});
            if (reg64(ctx, 2) != 0 && in != 0)
                g.st32(in + 4, g.ld32(in + 4) + 8);
        }
        // tag 6: three floats, read to the stack first
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), tag6, 4});
        if (reg64(ctx, 2) != 0 && g.ld32(tag6) == 6)
        {
            jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), sp, 0xC});
            if (reg64(ctx, 2) != 0)
            {
                g.st32(list + 0x44, g.ld32(sp));
                g.st32(list + 0x48, g.ld32(sp + 4));
                g.st32(list + 0x4C, g.ld32(sp + 8));
                if (in != 0)
                    g.st32(in + 4, g.ld32(in + 4) + 0x10);
            }
        }
        // the sphere (its result is not checked)
        jal(rdram, ctx, runtime, 0x309C18u, {list + 0x50, in});
    }

    jal(rdram, ctx, runtime, 0x2D6500u, {list});
    g.st32(result, list);
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
