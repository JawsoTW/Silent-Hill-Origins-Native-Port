// 0x309AA8 WriteSphereChunk (v, out): writes tag 9, then a size-6 part with the three floats at v and a size-7 part with the four floats at v+0xC
// (with 0x249D70) to the stream out->+0 (each part skipped while there is no stream), moving out->+4 on by 0x10, 0x14 and 4;
// returns 1, or 0 when a write fails
#include "decomp_d.h"

PS2X_DECOMP(0x309AA8, WriteSphereChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = reg(ctx, 29), v = arg(ctx, 0), out = arg(ctx, 1);
    g.st32(sp + 0x20, 9);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp + 0x20, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    g.st32(sp + 0x24, 6);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp + 0x24, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    {
        const float x = g.ldf(v), y = g.ldf(v + 4), z = g.ldf(v + 8);
        const uint32_t stream = g.ld32(out);
        g.stf(sp, x);
        g.stf(sp + 4, y);
        g.stf(sp + 8, z);
        ctx->f[0] = x;
        if (stream != 0)
        {
            jal(rdram, ctx, runtime, 0x249D70u, {stream, sp, 0xC});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        }
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 0x10);
    g.st32(sp + 0x28, 7);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp + 0x28, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    {
        const uint32_t q = v + 0xC;
        g.stf(sp + 0x10, g.ldf(q));
        const uint32_t stream = g.ld32(out);
        g.stf(sp + 0x14, g.ldf(q + 4));
        g.stf(sp + 0x18, g.ldf(q + 8));
        ctx->f[0] = g.ldf(q + 0xC);
        g.stf(sp + 0x1C, ctx->f[0]);
        if (stream != 0)
        {
            jal(rdram, ctx, runtime, 0x249D70u, {stream, sp + 0x10, 0x10});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        }
    }
    if (out != 0)
    {
        g.st32(out + 4, g.ld32(out + 4) + 0x14);
        g.st32(out + 4, g.ld32(out + 4) + 4);
    }
    ret(ctx, 1);
}
