// 0x18B480 MapToRange_18B480(obj, pos, outX, outY, key t0): picks the two parts around the key (PickTwo_18A2A8
// (0x18A2A8)(obj, &pair, key); returns 0 without them), then maps pos linearly between the two parts' positions
// (GetPart40 0x13C330: x from +0, y from +8) onto their values +0x4C / +0x50 and stores the results as unsigned ints
// (SoftFloatToUInt 0x1F8088) in *outX / *outY.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x18B480, MapToRange_18B480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pos = arg(ctx, 1), outX = arg(ctx, 2), outY = arg(ctx, 3);
    const uint64_t key = reg64(ctx, 8);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];
    const Frame frame(ctx, 0x60);
    const uint32_t pair = frame.at(0);
    setReg(ctx, 5, pair);
    setReg64(ctx, 6, key);
    if (call(rdram, ctx, runtime, 0x18A2A8u) == 0)
        return ret(ctx, 0u);
    // one axis: from = part(a), to = part(b): (pos - from) / (to - from) * (b.value - a.value) + a.value
    const auto axis = [&](uint32_t partOff, uint32_t posOff, uint32_t valueOff) {
        const float from = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {g.ld32(pair)}) + partOff);
        ctx->f[21] = from;
        const float to = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {g.ld32(pair + 4)}) + partOff);
        ctx->f[20] = to;
        const float fromAgain = g.ldf(call(rdram, ctx, runtime, 0x13C330u, {g.ld32(pair)}) + partOff);
        const float span = sub_s(to, fromAgain);
        ctx->f[20] = span;
        const uint32_t a = g.ld32(pair), b = g.ld32(pair + 4);
        setReg(ctx, 3, b);
        setReg(ctx, 2, a);
        const float low = g.ldf(a + valueOff);
        const float range = sub_s(g.ldf(b + valueOff), low);
        ctx->f[0] = range;
        ctx->f[1] = low;
        ctx->f[12] = add_s(mul_s(div_s(sub_s(g.ldf(pos + posOff), ctx->f[21]), span), range), low);
        return call(rdram, ctx, runtime, 0x1F8088u);
    };
    g.st32(outX, axis(0, 0, 0x4C));
    g.st32(outY, axis(8, 4, 0x50));
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    retVoid(ctx);
}
