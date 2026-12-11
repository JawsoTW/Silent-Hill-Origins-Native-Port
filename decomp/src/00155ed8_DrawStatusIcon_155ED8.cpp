// 0x155ED8 DrawStatusIcon_155ED8(unused, texture, icon, alpha, fill, full, hurt, poisoned, show; f12 = tex scale,
// f13 = health): draws icon `icon` of the rect table 0x692A08 (x, y, w, h; 16 bytes each) twice with func_1B38A8
// (0x1B38A8) and CallHook730FF8_4 (0x1B3FE0): untextured (render state 1 = 0, hook 0x730FE8) in a dark colour (alpha
// 0x8B over the stack's leftover bytes), then with the texture in white at `alpha`. When the ninth (stack) argument
// is set and `fill` is 0, it adds the health overlay: colour by state (poisoned: 0xEC / 0xD1 / 0x1B; health >= 80:
// 0x1D / 0xCC / 0; >= 30: 0xB7 / 0x75 / 0x28; else 0xA6 / 0x35 / 0x35), Submit_1B4010 (0x1B4010)(poisoned ? hurt :
// full, full), and the rect at 0x6BF028. Returns the last hook's answer.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x155ED8, DrawStatusIcon_155ED8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t texture = arg(ctx, 1);
    const uint32_t icon = arg(ctx, 2);
    const uint32_t alpha = arg(ctx, 3) & 0xFF;
    const uint32_t fill = arg(ctx, 4), full = arg(ctx, 5), hurt = arg(ctx, 6), poisoned = arg(ctx, 7);
    const uint32_t show = g.ld32(reg(ctx, 29)); // the ninth argument, on the caller's stack
    const float texScale = ctx->f[12], health = ctx->f[13];
    const Frame frame(ctx, 0x210);
    const uint32_t setState = 0x730FE8u;
    const uint32_t quad = frame.at(0x10), dark = frame.at(0x110), light = frame.at(0x120), tint = frame.at(0x130);
    const float one = fbits(0x3F800000u);

    // draws a rect (x, y, w, h at rect) from the quad block in a colour
    const auto draw = [&](float x, float y, float w, float h, uint32_t colour) {
        g.stf(frame.at(0), one);
        g.stf(frame.at(8), one);
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = w;
        ctx->f[15] = h;
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[17] = texScale;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        call(rdram, ctx, runtime, 0x1B38A8u, {quad, colour, 0});
        return call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});
    };
    const uint32_t rect = 0x692A08u + (icon << 4);
    const auto drawIcon = [&](uint32_t colour) {
        return draw(g.ldf(rect), g.ldf(rect + 4), g.ldf(rect + 8), g.ldf(rect + 0xC), colour);
    };

    call(rdram, ctx, runtime, 0x3124F4u, {quad, 0, 0x100}); // memset
    call(rdram, ctx, runtime, g.ld32(setState), {1, 0});
    call(rdram, ctx, runtime, 0x3124F4u, {dark, 0, 4});
    g.st8(dark + 3, 0x8B);
    drawIcon(dark);
    call(rdram, ctx, runtime, 0x3124F4u, {light, 0, 4});
    g.st8(light + 2, 0xFF);
    g.st8(light, 0xFF);
    g.st8(light + 1, 0xFF);
    g.st8(light + 3, uint8_t(alpha));
    call(rdram, ctx, runtime, g.ld32(setState), {1, texture});
    const uint32_t answer = drawIcon(light);
    if (show == 0 || fill != 0)
        return ret(ctx, answer);

    // the health overlay
    g.st32(tint, g.ld32(light));
    uint8_t r, gr, b;
    // PS2RECOMP-QUIRK: c.le.s / c.lt.s go through the recompiler's FPU compares.
    if (poisoned != 0)
        r = 0xEC, gr = 0xD1, b = 0x1B;
    else if (le_s(fbits(0x42A00000u), health)) // 80 <= health
        r = 0x1D, gr = 0xCC, b = 0;
    else if (lt_s(health, fbits(0x42A00000u)) && le_s(fbits(0x41F00000u), health)) // 30 <= health < 80
        r = 0xB7, gr = 0x75, b = 0x28;
    else
        r = 0xA6, gr = 0x35, b = 0x35;
    g.st8(tint, r);
    g.st8(tint + 1, gr);
    g.st8(tint + 2, b);
    call(rdram, ctx, runtime, 0x1B4010u, {poisoned == 0 ? full : hurt, full});
    const uint32_t bar = 0x6BF028u;
    ret(ctx, draw(g.ldf(bar), g.ldf(bar + 4), g.ldf(bar + 8), g.ldf(bar + 0xC), tint));
}
