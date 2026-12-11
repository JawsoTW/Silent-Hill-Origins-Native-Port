// 0x30D888 WriteObjectChunk (obj, out): writes tag 0x1F, then size 3 and obj's type (the half at obj->+0x5C->+0, as a word) to the stream
// out->+0 (each part skipped while there is no stream; a failed type write only counts while the stream is still set),
// moves out->+4 on by 8, then lets the type's writer (+0x2C of obj->+0x5C) write the rest (obj, stream) and moves out->+4
// on by 4 plus what it returns; returns 1, or 0 when a write fails
#include "decomp_d.h"

PS2X_DECOMP(0x30D888, WriteObjectChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), out = arg(ctx, 1);
    g.st32(sp, 0x1F);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    g.st32(sp + 4, g.ld16(g.ld32(obj + 0x5C)));
    g.st32(sp + 8, 3);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp | 8, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp + 4, 4});
            if (reg64(ctx, 2) == 0 && g.ld32(out) != 0)
            {
                ret(ctx, 0);
                return;
            }
        }
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 8);
    const uint32_t writer = g.ld32(g.ld32(obj + 0x5C) + 0x2C);
    const uint32_t size = jal(rdram, ctx, runtime, writer, {obj, g.ld32(out)});
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4 + size);
    ret(ctx, 1);
}
