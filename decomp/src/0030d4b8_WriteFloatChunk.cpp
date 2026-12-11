// 0x30D4B8 WriteFloatChunk (obj, out): writes tag 0xF, then size 5 and the float 0x2A8B98(obj) (with 0x249D70) to the stream out->+0 (each
// part skipped while there is no stream) and moves out->+4 on by 12; returns 1, or 0 when a write fails
#include "decomp_d.h"

PS2X_DECOMP(0x30D4B8, WriteFloatChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), out = arg(ctx, 1);
    g.st32(sp, 0xF);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x2A8B98u, {obj});
    g.stf(sp + 4, ctx->f[0]);
    g.st32(sp + 8, 5);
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
            jal(rdram, ctx, runtime, 0x249D70u, {g.ld32(out), sp + 4, 4});
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, 0);
                return;
            }
        }
    }
    if (out != 0)
    {
        g.st32(out + 4, g.ld32(out + 4) + 8);
        g.st32(out + 4, g.ld32(out + 4) + 4);
    }
    ret(ctx, 1);
}
