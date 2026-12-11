// 0x22BC38 AverageColor22BC38(out, sum) (RenderWare palette quantizer): sum = {weight, r, g, b, a} floats. Divides
// the four channels by the weight into a colour on the stack {r, g, b, a}, lets 0x22B680 adjust it in place, then
// scales each channel by 255.99 (bits 0x437FFD71), converts it to an integer (cvt.w.s) and stores it as out's RGBA
// bytes, 255 for anything >= 255 (smaller values, negative ones too, keep their low byte).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x22BC38, AverageColor22BC38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the callee is handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t out = arg(ctx, 0), sum = arg(ctx, 1), colour = frame.at(0);
    const float inv = div_s(fbits(0x3F800000u), g.ldf(sum));
    const float a = mul_s(g.ldf(sum + 0x10u), inv), r = mul_s(g.ldf(sum + 4u), inv);
    const float gr = mul_s(g.ldf(sum + 8u), inv), b = mul_s(g.ldf(sum + 0xCu), inv);
    g.stf(colour + 0xCu, a);
    g.stf(colour + 0u, r);
    g.stf(colour + 4u, gr);
    g.stf(colour + 8u, b);
    ctx->f[0] = inv;
    ctx->f[1] = r;
    ctx->f[2] = gr;
    ctx->f[3] = b;
    ctx->f[4] = a;
    call(rdram, ctx, runtime, 0x22B680u, {colour});
    const float scale = fbits(0x437FFD71u);
    ctx->f[2] = mul_s(g.ldf(colour + 0u), scale);
    ctx->f[3] = mul_s(g.ldf(colour + 4u), scale);
    ctx->f[1] = mul_s(g.ldf(colour + 8u), scale);
    ctx->f[4] = mul_s(g.ldf(colour + 0xCu), scale);
    const int32_t channel[4] = {cvtws(ctx->f[2]), cvtws(ctx->f[3]), cvtws(ctx->f[1]), cvtws(ctx->f[4])};
    for (uint32_t i = 0; i < 4; ++i)
        g.st32(frame.at(0x10u + 4u * i), static_cast<uint32_t>(channel[i]));
    std::memcpy(&ctx->f[0], &channel[3], 4);
    setReg(ctx, 4, 0xFF);
    setReg(ctx, 3, channel[0] < 0xFF ? 1 : 0);
    uint32_t v0 = 0;
    for (uint32_t i = 0; i < 4; ++i)
    {
        g.st8(out + i, 0xFF);
        v0 = channel[i] < 0xFF ? 1u : 0u;
        if (v0)
        {
            v0 = g.ld8(frame.at(0x10u + 4u * i));
            g.st8(out + i, static_cast<uint8_t>(v0));
        }
    }
    return ret(ctx, v0);
}
