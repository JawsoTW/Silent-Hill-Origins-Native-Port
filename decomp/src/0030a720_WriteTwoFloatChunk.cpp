// 0x30A720 WriteTwoFloatChunk (obj, out): writes tag 0x11, then two size-5 parts with obj's 0x310FE0 and 0x310FE8 floats (with 0x249D70) to the
// stream out->+0 (each part skipped while there is no stream), moving out->+4 on by 8, 8 and 4; returns 1, or 0 when a write
// fails
#include "decomp_d.h"

PS2X_DECOMP(0x30A720, WriteTwoFloatChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), out = arg(ctx, 1);
    g.st32(sp, 0x11);
    if (g.ld32(out) != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sp, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x310FE0u, {obj});
    g.stf(sp + 4, ctx->f[0]);
    jal(rdram, ctx, runtime, 0x310FE8u, {obj});
    g.stf(sp + 0xC, ctx->f[0]);
    // two parts: size 5 (at sp+8, then sp+0x10) and the float (sp+4, then sp+0xC)
    const uint32_t sizeAt[2] = {sp | 8, sp + 0x10}, valueAt[2] = {sp + 4, sp + 0xC};
    for (int part = 0; part < 2; part++)
    {
        g.st32(sizeAt[part], 5);
        if (g.ld32(out) != 0)
        {
            jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(out), sizeAt[part], 4});
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, 0);
                return;
            }
            if (g.ld32(out) != 0)
            {
                jal(rdram, ctx, runtime, 0x249D70u, {g.ld32(out), valueAt[part], 4});
                if (reg64(ctx, 2) == 0)
                {
                    ret(ctx, 0);
                    return;
                }
            }
        }
        if (out != 0)
            g.st32(out + 4, g.ld32(out + 4) + 8);
    }
    if (out != 0)
        g.st32(out + 4, g.ld32(out + 4) + 4);
    ret(ctx, 1);
}
