// 0x30D598 WriteVectorChunk (obj, out): writes tag 0x10, then size 6 and the three floats 0x2A8240(obj, &v) gives (with 0x249D70) to the
// stream out->+0 (each part skipped while there is no stream) and moves out->+4 on by 0x14; returns 1, or 0 when a write
// fails
#include "decomp_d.h"

PS2X_DECOMP(0x30D598, WriteVectorChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), out = arg(ctx, 1);
    g.st32(sp + 0x20, 0x10);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp + 0x20, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x2A8240u, {obj, sp});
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
    const uint32_t stream = g.ld32(out);
    g.stf(sp + 0x10, g.ldf(sp));
    g.stf(sp + 0x14, g.ldf(sp + 4));
    ctx->f[0] = g.ldf(sp + 8);
    g.stf(sp + 0x18, ctx->f[0]);
    if (stream != 0)
    {
        jal(rdram, ctx, runtime, 0x249D70u, {stream, sp + 0x10, 0xC});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (out != 0)
    {
        g.st32(out + 4, g.ld32(out + 4) + 0x10);
        g.st32(out + 4, g.ld32(out + 4) + 4);
    }
    ret(ctx, 1);
}
