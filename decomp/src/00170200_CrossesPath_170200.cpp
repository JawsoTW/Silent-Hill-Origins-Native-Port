// 0x170200 CrossesPath_170200(obj, seg): seg holds two points (x +0, z +8 and x +0xC, z +0x14); copies them to the
// stack as {x0, z0, x1, z1} and tests that segment against each edge of the path GetField0_196A80 (0x196A80)(obj +
// 0xF0) = {count, points (12 bytes, x +0 z +8)} with func_16FA68 (0x16FA68)(&seg, &edge, -, edge's second point).
// Returns 1 on the first hit, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x170200, CrossesPath_170200, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), seg = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = frame.at(0);
    ctx->f[3] = g.ldf(seg + 0x14);
    ctx->f[0] = g.ldf(seg + 0);
    ctx->f[1] = g.ldf(seg + 8);
    ctx->f[2] = g.ldf(seg + 0xC);
    g.stf(sp + 0, ctx->f[0]);
    g.stf(sp + 4, ctx->f[1]);
    g.stf(sp + 8, ctx->f[2]);
    g.stf(sp + 0xC, ctx->f[3]);
    setReg64(ctx, 2, g.ld64(sp));
    setReg64(ctx, 3, g.ld64(sp + 8));
    g.st64(sp + 0x10, g.ld64(sp));
    g.st64(sp + 0x18, g.ld64(sp + 8));
    const uint32_t path = call(rdram, ctx, runtime, 0x196A80u, {obj + 0xF0});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(path) - 1); ++i)
    {
        const uint32_t point = g.ld32(path + 4) + i * 12;
        ctx->f[0] = g.ldf(point + 0);
        g.stf(sp + 0x40, ctx->f[0]);
        ctx->f[0] = g.ldf(g.ld32(path + 4) + i * 12 + 8);
        g.stf(sp + 0x44, ctx->f[0]);
        ctx->f[0] = g.ldf(g.ld32(path + 4) + i * 12 + 0xC);
        g.stf(sp + 0x50, ctx->f[0]);
        ctx->f[0] = g.ldf(g.ld32(path + 4) + i * 12 + 0x14);
        g.stf(sp + 0x54, ctx->f[0]);
        g.st64(sp + 0x30, g.ld64(sp + 0x40));
        const uint64_t second = g.ld64(sp + 0x50);
        g.st64(sp + 0x38, second);
        setReg(ctx, 4, sp + 0x10);
        setReg(ctx, 5, sp + 0x30);
        setReg64(ctx, 7, second);
        if (call(rdram, ctx, runtime, 0x16FA68u) != 0)
            return ret(ctx, 1u);
    }
    ret(ctx, 0u);
}
