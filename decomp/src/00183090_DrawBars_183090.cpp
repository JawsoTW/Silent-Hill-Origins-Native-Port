// 0x183090 DrawBars_183090(unused, texture): saves render states 9 / 2 / 0xE / 6 / 8 / 0xC / 7 (get hook 0x730FEC,
// out-words on the stack) and sets them to 2 / 3 / 0 / 0 / 0 / 1 / 2 (set hook 0x730FE8). With a texture it also
// sets state 1 to 0 and draws two 512 x 40 bars, at y = 0 and y = 408, from a cleared 0x100-byte quad block on the
// stack (memset) with the quad set 0x697F20 (func_1B38A8 (0x1B38A8) with x/y/w/h in f12-f15, the depth 0x730FE0
// in f16, 1 / texture+0x80 in f17, f18 / f19 = 0 and 1.0 at sp+0 / sp+8; then CallHook730FF8_4 (0x1B3FE0)(quad, 4)).
// Puts the seven states back and returns the last hook's answer.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x183090, DrawBars_183090, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t texture = arg(ctx, 1);
    const Frame frame(ctx, 0x1B0);
    const uint32_t hooks = 0x730FC8u;
    const uint32_t setState = hooks + 0x20, getState = hooks + 0x24;
    static const uint32_t kStates[7] = {9, 2, 0xE, 6, 8, 0xC, 7};
    static const uint32_t kValues[7] = {2, 3, 0, 0, 0, 1, 2};

    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, g.ld32(getState), {kStates[k], frame.at(0x110 + 4 * k)});
    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, g.ld32(setState), {kStates[k], kValues[k]});

    if (texture != 0)
    {
        call(rdram, ctx, runtime, g.ld32(setState), {1, 0});
        const float one = fbits(0x3F800000u), zero = 0.0f;
        // PS2RECOMP-QUIRK: div.s goes through the recompiler's FPU helper.
        const float texScale = div_s(one, g.ldf(texture + 0x80));
        const uint32_t quad = frame.at(0x10);
        call(rdram, ctx, runtime, 0x3124F4u, {quad, 0, 0x100}); // memset
        const auto drawBar = [&](float y) {
            g.stf(frame.at(0), one);
            g.stf(frame.at(8), one);
            ctx->f[12] = zero;
            ctx->f[13] = y;
            ctx->f[14] = fbits(0x44000000u); // 512
            ctx->f[15] = fbits(0x42200000u); // 40
            ctx->f[16] = g.ldf(hooks + 0x18);
            ctx->f[17] = texScale;
            ctx->f[18] = zero;
            ctx->f[19] = zero;
            call(rdram, ctx, runtime, 0x1B38A8u, {quad, 0x697F20u, 0});
            call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});
        };
        drawBar(zero);
        drawBar(fbits(0x43CC0000u)); // 408
    }

    uint32_t answer = 0;
    for (uint32_t k = 0; k < 7; ++k)
        answer = call(rdram, ctx, runtime, g.ld32(setState), {kStates[k], g.ld32(frame.at(0x110 + 4 * k))});
    ret(ctx, answer);
}
