// 0x22B6E0 AddColorSample22B6E0(accum, rgba, weight): one step of a colour sum (+0 total weight, +4..+0x10 the RGBA
// sums, +0x14 the weighted squared lengths). The colour's bytes are cut to the low 8 - [gp-0x7C08] bits, turned into
// 0..1 floats (/ 255) and passed through 0x22B648; then weight goes to +0, weight times the squared length to
// +0x14 and weight times each channel to the sums. Gives back whatever 0x22B648 left in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x22B6E0, AddColorSample22B6E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (0x22B648 gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    g.stf(frame.at(0x40), ctx->f[20]);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t accum = arg(ctx, 0), rgba = arg(ctx, 1);
    const float weight = ctx->f[12];
    const uint32_t mask = ((1u << ((8u - g.ld32(reg(ctx, 28) - 0x7C08u)) & 31u)) - 1u) & 0xFFu;
    const uint32_t blueByte = g.ld8(rgba + 2u);
    const uint32_t r = g.ld8(rgba) & mask, gr = g.ld8(rgba + 1u) & mask, b = blueByte & mask,
                   a = g.ld8(rgba + 3u) & mask;
    const uint32_t bytes = frame.at(0x10);
    g.st8(bytes, static_cast<uint8_t>(r));
    g.st8(bytes + 1u, static_cast<uint8_t>(gr));
    g.st8(bytes + 2u, static_cast<uint8_t>(b));
    g.st8(bytes + 3u, static_cast<uint8_t>(a));
    const float k = fbits(0x3B808081u); // 1 / 255
    const uint32_t colour = frame.at(0);
    ctx->f[4] = mul_s(cvtsw(static_cast<int32_t>(r)), k);
    ctx->f[1] = mul_s(cvtsw(static_cast<int32_t>(gr)), k);
    ctx->f[0] = mul_s(cvtsw(static_cast<int32_t>(a)), k);
    ctx->f[3] = mul_s(cvtsw(static_cast<int32_t>(b)), k);
    ctx->f[2] = k;
    ctx->f[20] = weight;
    g.stf(colour, ctx->f[4]);
    g.stf(colour + 4u, ctx->f[1]);
    g.stf(colour + 0xCu, ctx->f[0]);
    g.stf(colour + 8u, ctx->f[3]);
    // the registers the game leaves for the call
    setReg64(ctx, 2, a);
    setReg64(ctx, 3, b);
    setReg64(ctx, 6, r);
    setReg64(ctx, 7, a);
    setReg64(ctx, 8, blueByte);
    call(rdram, ctx, runtime, 0x22B648u, {colour});
    const uint64_t v0 = reg64(ctx, 2); // what 0x22B648 leaves
    float c[4];
    for (uint32_t i = 0; i < 4; ++i)
        c[i] = g.ldf(colour + 4u * i);
    const float lengthSq = add_s(add_s(add_s(mul_s(c[0], c[0]), mul_s(c[1], c[1])), mul_s(c[2], c[2])),
                                 mul_s(c[3], c[3]));
    const float total = g.ldf(accum), spread = g.ldf(accum + 0x14u);
    g.stf(accum, add_s(total, weight));
    g.stf(accum + 0x14u, add_s(spread, mul_s(weight, lengthSq)));
    float scaled[4];
    for (uint32_t i = 0; i < 4; ++i)
        scaled[i] = mul_s(c[i], weight);
    g.stf(colour, scaled[0]);
    g.stf(colour + 0xCu, scaled[3]);
    g.stf(colour + 4u, scaled[1]);
    g.stf(colour + 8u, scaled[2]);
    float sums[4];
    for (uint32_t i = 0; i < 4; ++i)
        sums[i] = add_s(g.ldf(accum + 4u + 4u * i), scaled[i]);
    for (uint32_t i = 0; i < 4; ++i)
        g.stf(accum + 4u + 4u * i, sums[i]);
    ctx->f[0] = sums[0];
    ctx->f[3] = sums[1];
    ctx->f[1] = sums[2];
    ctx->f[2] = sums[3];
    ctx->f[4] = scaled[2];
    ctx->f[5] = scaled[3];
    ctx->f[6] = scaled[1];
    ctx->f[7] = mul_s(c[1], c[1]);
    ctx->f[8] = mul_s(c[2], c[2]);
    ctx->f[9] = mul_s(c[3], c[3]);
    ctx->f[20] = g.ldf(frame.at(0x40));
    return ret(ctx, static_cast<uint32_t>(v0));
}
