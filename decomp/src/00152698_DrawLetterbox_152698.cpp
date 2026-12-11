// 0x152698 DrawLetterbox_152698(bars, msg): with bars+0x44 on and a texture (*(msg+4))+0xC, draws the two black
// bars of the letterbox: saves render states 8 / 6 / 7 / 9 / 0xC / 0x14 (get hook 0x730FEC, out-words on the
// stack), sets them to 0 / 0 / 2 / 2 / 1 / 1 (set hook 0x730FE8), draws a 512-wide quad of height
// bars+0x48 * 4 * 40 at the top and one at 448 - height (func_1B38A8 (0x1B38A8)(bars+0x50, bars+0x4C, 0) with
// x/y/w/h in f12-f15, the depth 0x730FE0 in f16, 1 / texture+0x80 in f17, f18 / f19 = 0 and 1.0 at sp+0 / sp+8),
// each followed by CallHook730FF8_4 (0x1B3FE0)(bars+0x50, 4), then puts the six states back. Returns the last
// hook's answer, or 0 when it draws nothing.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x152698, DrawLetterbox_152698, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bars = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    if (g.ld32(bars + 0x44) == 0)
        return ret(ctx, 0);
    const uint32_t data = g.ld32(msg + 4);
    if (g.ld32(data + 0xC) == 0)
        return ret(ctx, 0);
    const Frame frame(ctx, 0xD0);
    const uint32_t hooks = 0x730FC8u;
    const uint32_t setState = hooks + 0x20, getState = hooks + 0x24;
    const uint32_t quads = bars + 0x50, quadSet = bars + 0x4C;
    static const uint32_t kStates[6] = {8, 6, 7, 9, 0xC, 0x14};
    static const uint32_t kValues[6] = {0, 0, 2, 2, 1, 1};
    const float one = fbits(0x3F800000u), zero = 0.0f, width = fbits(0x44000000u); // 1, 0, 512

    for (uint32_t k = 0; k < 6; ++k)
        call(rdram, ctx, runtime, g.ld32(getState), {kStates[k], frame.at(0x10 + 4 * k)});
    for (uint32_t k = 0; k < 6; ++k)
        call(rdram, ctx, runtime, g.ld32(setState), {kStates[k], kValues[k]});

    // PS2RECOMP-QUIRK: div.s / mul.s / sub.s go through the recompiler's FPU helpers.
    const uint32_t texture = g.ld32(data + 0xC);
    ctx->f[0] = fbits(0x40800000u); // 4
    ctx->f[1] = fbits(0x42200000u); // 40
    const float texScale = div_s(one, g.ldf(texture + 0x80));
    const float height = mul_s(mul_s(g.ldf(bars + 0x48), ctx->f[0]), ctx->f[1]);
    const auto drawBar = [&](float y) {
        g.stf(frame.at(0), one);
        g.stf(frame.at(8), one);
        ctx->f[12] = zero;
        ctx->f[13] = y;
        ctx->f[14] = width;
        ctx->f[15] = height;
        ctx->f[16] = g.ldf(hooks + 0x18);
        ctx->f[17] = texScale;
        ctx->f[18] = zero;
        ctx->f[19] = zero;
        call(rdram, ctx, runtime, 0x1B38A8u, {quads, quadSet, 0});
        call(rdram, ctx, runtime, 0x1B3FE0u, {quads, 4});
    };
    drawBar(zero);
    drawBar(sub_s(fbits(0x43E00000u), height)); // 448 - height

    uint32_t answer = 0;
    for (uint32_t k = 0; k < 6; ++k)
        answer = call(rdram, ctx, runtime, g.ld32(setState), {kStates[k], g.ld32(frame.at(0x10 + 4 * k))});
    ret(ctx, answer);
}
