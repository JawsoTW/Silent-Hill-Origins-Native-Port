// 0x309C18 ReadSphereChunk (v, in): reads tag 9, then a size-6 part (three floats to v) and a size-7 part (four floats to v+0xC) from the stream
// in->+0 (tag and sizes whole words), moving in->+4 on by 0x10, 0x14 and 4; returns 1, or 0 when a read fails or a word is
// wrong
#include "decomp_d.h"

PS2X_DECOMP(0x309C18, ReadSphereChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), v = arg(ctx, 0), in = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x20, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x20) != 9)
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
    jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), sp, 0xC});
    ctx->f[0] = g.ldf(sp);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    {
        const float y = g.ldf(sp + 4), z = g.ldf(sp + 8);
        g.stf(v, ctx->f[0]);
        g.stf(v + 4, y);
        g.stf(v + 8, z);
    }
    if (in != 0)
        g.st32(in + 4, g.ld32(in + 4) + 0x10);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(in), sp + 0x28, 4});
    if (reg64(ctx, 2) == 0 || g.ld32(sp + 0x28) != 7)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(in), sp + 0x10, 0x10});
    ctx->f[0] = g.ldf(sp + 0x10);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    {
        const uint32_t q = v + 0xC;
        const float b = g.ldf(sp + 0x14);
        g.stf(q, ctx->f[0]);
        g.stf(q + 4, b);
        ctx->f[0] = g.ldf(sp + 0x18);
        g.stf(q + 8, ctx->f[0]);
        g.stf(q + 0xC, g.ldf(sp + 0x1C));
    }
    if (in != 0)
    {
        g.st32(in + 4, g.ld32(in + 4) + 0x14);
        g.st32(in + 4, g.ld32(in + 4) + 4);
    }
    ret(ctx, 1);
}
