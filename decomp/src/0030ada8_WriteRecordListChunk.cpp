// 0x30ADA8 WriteRecordListChunk (obj, out): writes tag 0x10015, then size 3 and the record count (0x2D69A0(obj)) and each record
// (0x30B950(Record60At(obj, i), out)); then tag 5 and the float at obj+0x40, tag 6 and the three floats at obj+0x44, and the sphere at
// obj+0x50 (WriteSphereChunk); every write is skipped while out->+0 has no stream; out->+4 grows 8 / 8 / 16 / 4; returns 1, or 0 when
// the first writes or a record fail (the game goes on when the tag 5 / 6 writes fail)
#include "decomp_d.h"

PS2X_DECOMP(0x30ADA8, WriteRecordListChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t tag = sp + 0x10, count = sp + 0x14, size = sp + 0x18, tag5 = sp + 0x1C, tag6 = sp + 0x20;

    // the list head: tag, then size and count
    g.st32(tag, 0x10015u);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x2D69A0u, {obj});
    g.st32(count, reg(ctx, 2));
    g.st32(size, 3);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), size, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), count, 4});
            if (reg64(ctx, 2) == 0 && g.ld32(out) != 0)
            {
                ret(ctx, 0);
                return;
            }
        }
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 8);

    // the records
    for (uint32_t i = 0; i < g.ld32(count); i++)
    {
        jal(rdram, ctx, runtime, 0x2D69A8u, {obj, i});
        jal(rdram, ctx, runtime, 0x30B950u, {reg(ctx, 2), out});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }

    // tag 5: one float (a failed write only skips the rest of this part)
    g.st32(tag5, 5);
    bool ok = true;
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag5, 4});
        ok = reg64(ctx, 2) != 0;
        if (ok && g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249D70u, {g.ld32(out), obj + 0x40, 4});
            ok = reg64(ctx, 2) != 0;
        }
    }
    if (ok && out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 8);

    // tag 6: three floats, copied to the stack first
    g.st32(tag6, 6);
    ok = true;
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), tag6, 4});
        ok = reg64(ctx, 2) != 0;
    }
    if (ok)
    {
        g.st32(sp, g.ld32(obj + 0x44));
        g.st32(sp + 4, g.ld32(obj + 0x48));
        g.st32(sp + 8, g.ld32(obj + 0x4C));
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249D70u, {g.ld32(out), sp, 0xC});
            ok = reg64(ctx, 2) != 0;
        }
        if (ok && out != 0)
            g.st32(out + 4, g.ld32(out + 4) + 0x10);
    }

    // the sphere (its result is not checked)
    jal(rdram, ctx, runtime, 0x309AA8u, {obj + 0x50, out});
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4);
    ret(ctx, 1);
}
