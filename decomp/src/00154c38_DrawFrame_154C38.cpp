// 0x154C38 DrawFrame_154C38(obj, f12 = alpha): builds a cleared 0x100-byte draw block at sp+0x10 (memset (0x3124F4))
// and the colour {0xFF, 0xFF, 0xFF, obj+0xEF} at sp+0x110, submits obj+0xFC (Submit_1B4010 (0x1B4010)), then draws
// two 8 x 52 bars at the box 0x692A28 (x - 1, y - 1) and (x + w + 1 - 8, y - 1) with func_1B38A8 (0x1B38A8)(block,
// colour, 0) (f12-f19 = x, y, 8, 52, the word 0x730FE0, alpha, 0, 0; 1.0 at sp+0 / sp+8), each flushed with
// CallHook730FF8_4 (0x1B3FE0)(block, 4) (the second after func_1B3490 (0x1B3490)(block, 0) with f12 = pi, f13 =
// f14 = 0).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x154C38, DrawFrame_154C38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float alpha = ctx->f[12];
    const Frame frame(ctx, 0x1B0);
    const uint32_t block = frame.at(0x10), colour = frame.at(0x110), bytes = frame.at(0x120);
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0, 0x100});
    call(rdram, ctx, runtime, 0x3124F4u, {bytes, 0, 4});
    const float x = g.ldf(0x692A28u);
    ctx->f[0] = g.ldf(0x692A30u);
    const float left = sub_s(x, 1.0f);
    g.st8(bytes + 2, 0xFF);
    float right = add_s(x, ctx->f[0]);
    g.st8(bytes + 3, g.ld8(obj + 0xEF));
    const float y0 = g.ldf(0x692A2Cu);
    const uint32_t texture = g.ld32(obj + 0xFC);
    right = add_s(right, 1.0f);
    g.st8(bytes + 0, 0xFF);
    g.st8(bytes + 1, 0xFF);
    const float y = sub_s(y0, 1.0f);
    g.st32(colour, g.ld32(bytes));
    right = sub_s(right, 8.0f);
    call(rdram, ctx, runtime, 0x1B4010u, {texture});
    const auto bar = [&](float at) {
        g.stf(frame.at(0), 1.0f);
        g.stf(frame.at(8), 1.0f);
        ctx->f[12] = at;
        ctx->f[13] = y;
        ctx->f[14] = 8.0f;
        ctx->f[15] = 52.0f;
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[17] = alpha;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        call(rdram, ctx, runtime, 0x1B38A8u, {block, colour, 0});
    };
    bar(left);
    call(rdram, ctx, runtime, 0x1B3FE0u, {block, 4});
    bar(right);
    ctx->f[12] = fbits(0x40490FDAu); // pi
    ctx->f[13] = 0.0f;
    ctx->f[14] = 0.0f;
    call(rdram, ctx, runtime, 0x1B3490u, {block, 0});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1B3FE0u, {block, 4})), retVoid(ctx));
}
