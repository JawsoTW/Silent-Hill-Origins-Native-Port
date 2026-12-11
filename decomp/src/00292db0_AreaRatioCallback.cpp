// 0x292DB0 AreaRatioCallback(entry, data): ApplyAreaRatio's callback: records the entry in data (+8, with +0xC and
// +0x10 cleared), lets 0x255168(data->0, 0x292E58, data) add up +0xC (a total) and +0x10 (a count), and when the count
// is above 0 passes -log2(total / count) (0x308E78 is the natural log: ln(x) / ln(2)) to 0x231600(entry). Returns the
// entry.
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x292DB0, AreaRatioCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t entry = arg(ctx, 0), data = arg(ctx, 1);
    const float savedF20 = ctx->f[20];
    g.st32(data + 8u, entry);
    g.st32(data + 0xCu, 0);
    g.st32(data + 0x10u, 0);
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(data), 0x292E58u, data});
    const int32_t count = static_cast<int32_t>(g.ld32(data + 0x10u));
    if (count <= 0)
        return ret(ctx, entry);
    const float countF = cvtsw(count);
    ctx->f[0] = countF;
    ctx->f[12] = div_s(g.ldf(data + 0xCu), countF);
    call(rdram, ctx, runtime, 0x308E78u);
    ctx->f[20] = ctx->f[0];
    ctx->f[12] = 2.0f;
    call(rdram, ctx, runtime, 0x308E78u);
    const float exponent = div_s(ctx->f[20], ctx->f[0]);
    ctx->f[20] = exponent;
    ctx->f[12] = neg_s(exponent);
    call(rdram, ctx, runtime, 0x231600u, {entry});
    ctx->f[20] = savedF20;
    return ret(ctx, entry);
}
