// 0x30DB38 ReadFloatChunk (obj, in): reads tag 0xF, size 5 (each a whole word, else 0) and one float from the stream in->+0, moves in->+4
// on by 8, hands the float to 0x2A8B38(obj; f12 = 1, f13 = the float) and moves in->+4 on by 4 more; returns 1, or 0
// when a read fails or a word is wrong
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x30DB38, ReadFloatChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp) != 0xF)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp | 8, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 8) != 5)
    {
        ctx->f[13] = g.ldf(sp + 4);
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), sp + 4, 4});
    const bool ok = reg64(ctx, 2) != 0;
    if (ok && in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 8);
    ctx->f[13] = g.ldf(sp + 4);
    if (!ok)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[12] = fbits(0x3F800000u);
    jal(rdram, ctx, runtime, 0x2A8B38u, {obj});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
