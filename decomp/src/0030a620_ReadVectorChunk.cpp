// 0x30A620 ReadVectorChunk (obj, in): reads tag 0x10 and size 6 (each a whole word, else 0) and three floats (0x249EA8) from the stream
// in->+0, moves in->+4 on by 0x10, hands the floats to 0x2A81F8(obj, &v) and moves in->+4 on by 4 more; returns 1, or 0
// when a read fails or a word is wrong
#include "decomp_d.h"

PS2X_DECOMP(0x30A620, ReadVectorChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), in = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x20, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x20) != 0x10)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x24, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x24) != 6)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), sp + 0x10, 0xC});
    ctx->f[0] = g.ldf(sp + 0x10);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.stf(sp, ctx->f[0]);
    g.stf(sp + 4, g.ldf(sp + 0x14));
    g.stf(sp + 8, g.ldf(sp + 0x18));
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 0x10);
    jal(rdram, ctx, runtime, 0x2A81F8u, {obj, sp});
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 4);
    ret(ctx, 1);
}
