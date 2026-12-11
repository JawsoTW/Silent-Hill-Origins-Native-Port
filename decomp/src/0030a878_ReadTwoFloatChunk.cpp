// 0x30A878 ReadTwoFloatChunk (obj, in): reads tag 0x11 and two parts of size 5 and one float each from the stream in->+0 (moving in->+4 on by 8 per
// part; tag and sizes must be whole words), then hands the floats to 0x310F90(obj; f12, f13) and moves in->+4 on by 4;
// returns 1, or 0 when a read fails or a word is wrong
#include "decomp_d.h"

PS2X_DECOMP(0x30A878, ReadTwoFloatChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp) != 0x11)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t sizeAt[2] = {sp | 8, sp + 0x10}, valueAt[2] = {sp + 4, sp + 0xC};
    for (int part = 0; part < 2; part++)
    {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sizeAt[part], 4});
        bool ok = reg64(ctx, 2) != 0 && g.ld32(sizeAt[part]) == 5;
        if (ok)
        {
            jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), valueAt[part], 4});
            ok = reg64(ctx, 2) != 0;
        }
        if (!ok)
        {
            if (part == 1)
                ctx->f[12] = g.ldf(sp + 4);
            ret(ctx, 0);
            return;
        }
        if (in != 0)
            g.st32(in + 4, g.ld32(in + 4) + 8);
    }
    ctx->f[12] = g.ldf(sp + 4);
    ctx->f[13] = g.ldf(sp + 0xC);
    jal(rdram, ctx, runtime, 0x310F90u, {obj});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
