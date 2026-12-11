// 0x22B868 AddWeightedColor22B868(accum, rgba): one step of a weighted colour sum (+0 weight, +4..+0x10 the RGBA
// sums, +0x14 what is left): the left-over drops by the sums' squared length over the weight (not below 0), the
// colour's bytes go to 0..1 floats (/ 255), through 0x22B648, and weight times each is added to the sums.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x22B868, AddWeightedColor22B868, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    // the game's own frame holds what its prologue saved (0x22B648 gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t accum = arg(ctx, 0), rgba = arg(ctx, 1);
    const float r = g.ldf(accum + 4u), gr = g.ldf(accum + 8u), b = g.ldf(accum + 0xCu), a = g.ldf(accum + 0x10u);
    const float lengthSq = add_s(add_s(add_s(mul_s(r, r), mul_s(gr, gr)), mul_s(b, b)), mul_s(a, a));
    const float left = sub_s(g.ldf(accum + 0x14u), div_s(lengthSq, g.ldf(accum)));
    g.stf(accum + 0x14u, lt_s(left, 0.0f) ? 0.0f : left);
    const float k = fbits(0x3B808081u); // 1 / 255
    const uint32_t colour = frame.at(0);
    ctx->f[4] = mul_s(cvtsw(g.ld8(rgba + 3u)), k);
    ctx->f[2] = mul_s(cvtsw(g.ld8(rgba)), k);
    ctx->f[3] = mul_s(cvtsw(g.ld8(rgba + 1u)), k);
    ctx->f[1] = mul_s(cvtsw(g.ld8(rgba + 2u)), k);
    ctx->f[0] = k;
    ctx->f[5] = g.ldf(accum);
    ctx->f[6] = 0.0f;
    g.stf(colour + 0xCu, ctx->f[4]);
    g.stf(colour, ctx->f[2]);
    g.stf(colour + 4u, ctx->f[3]);
    g.stf(colour + 8u, ctx->f[1]);
    setReg(ctx, 2, g.ld8(rgba + 3u));
    call(rdram, ctx, runtime, 0x22B648u, {colour});
    const uint32_t v0 = reg(ctx, 2); // what 0x22B648 leaves
    const float weight = g.ldf(accum);
    float scaled[4];
    for (uint32_t i = 0; i < 4; ++i)
        scaled[i] = mul_s(g.ldf(colour + 4u * i), weight);
    for (uint32_t i = 0; i < 4; ++i)
        g.stf(colour + 4u * i, scaled[i]);
    float sums[4];
    for (uint32_t i = 0; i < 4; ++i)
        sums[i] = add_s(g.ldf(accum + 4u + 4u * i), scaled[i]);
    for (uint32_t i = 0; i < 4; ++i)
        g.stf(accum + 4u + 4u * i, sums[i]);
    ctx->f[0] = sums[0];
    ctx->f[3] = sums[1];
    ctx->f[1] = sums[2];
    ctx->f[2] = sums[3];
    ctx->f[4] = scaled[1];
    ctx->f[5] = scaled[2];
    ctx->f[6] = scaled[3];
    return ret(ctx, v0);
}
