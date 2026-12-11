// 0x1B1AF8 DrawLoadingIcon_1B1AF8(obj, f12 = speed): draws three 2D sprites through the draw table at 0x730FD8
// (+0x10 sets a draw state, +0x14 reads one). Each sprite takes a primitive from 0x1B33F8 (layer 1 when +0x22C or
// +0x234 is set, else 0; then 8; then 9), sets its blend bits (+0x50 = (+0x50 & 0xFFFF00FF) | 0x3300) and binds it
// (state 1), then is drawn by 0x1B38A8 + 0x1B3FE0 with a colour on the stack. The first is 32x32 at (224, 362).
// When +0x22C or +0x234 is set, a second one 40x40 at (220, 358) follows (grey when +0x234 is 0) with states 10 / 11
// set to 5 / 2 around it and put back after; +0x22C is cleared either way. The third is 24x24 at (228, 350 + 4 *
// 0x26C590(angle * pi / 180)), where the angle at 0x3391EC advances by speed * 1800 and wraps at 360.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B1AF8, DrawLoadingIcon_1B1AF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float speed = ctx->f[12];
    Frame f(ctx, 0x1C0);
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        const uint32_t slots[6] = {0x190u, 0x180u, 0x170u, 0x160u, 0x150u, 0x140u}; // s0 .. s5
        for (uint32_t k = 0; k < 6; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x130u), reg64(ctx, 31));
        g.stf(f.at(0x1B0u), ctx->f[22]);
        g.stf(f.at(0x1A8u), ctx->f[21]);
        g.stf(f.at(0x1A0u), ctx->f[20]);
    }
    const uint32_t table = 0x730FD8u, quad = f.at(0x10u), colour = f.at(0x110u);
    auto setState = [&](uint32_t what, uint32_t value) { call(rdram, ctx, runtime, g.ld32(table + 0x10u), {what, value}); };
    auto bindPrim = [&](uint32_t layer)
    {
        const uint32_t prim = call(rdram, ctx, runtime, 0x1B33F8u, {layer});
        const uint32_t bits = g.ld32(prim + 0x50u);
        const uint32_t first = g.ld32(prim);
        g.st32(prim + 0x50u, (bits & 0xFFFF00FFu) | 0x3300u);
        call(rdram, ctx, runtime, g.ld32(table + 0x10u), {1, first, prim});
    };
    auto drawSprite = [&](float x, float y, float size, float u)
    {
        ctx->f[12] = x; ctx->f[13] = y; ctx->f[14] = size; ctx->f[15] = size;
        ctx->f[16] = u; ctx->f[17] = 1.0f; ctx->f[18] = 0.0f; ctx->f[19] = 0.0f;
        g.stf(f.at(0x0u), 1.0f);
        g.stf(f.at(0x8u), 1.0f);
        call(rdram, ctx, runtime, 0x1B38A8u, {quad, colour, 0});
        call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});
    };
    auto setColour = [&](uint8_t rgb) { g.st8(colour + 2u, rgb); g.st8(colour + 0u, rgb); g.st8(colour + 1u, rgb); };
    setColour(0xFF);
    g.st8(colour + 3u, 0xFFu);
    bindPrim(g.ld32(obj + 0x22Cu) != 0 || g.ld32(obj + 0x234u) != 0 ? 1u : 0u);
    setState(9, 1);
    drawSprite(224.0f, 362.0f, 32.0f, g.ldf(table + 0x8u));
    if (g.ld32(obj + 0x22Cu) != 0 || g.ld32(obj + 0x234u) != 0)
    {
        if (g.ld32(obj + 0x234u) == 0)
            setColour(0x7F);
        bindPrim(8);
        const uint32_t saved = f.at(0x120u);
        call(rdram, ctx, runtime, g.ld32(table + 0x14u), {0xAu, saved});
        call(rdram, ctx, runtime, g.ld32(table + 0x14u), {0xBu, saved + 4u});
        setState(0xA, 5);
        setState(0xB, 2);
        drawSprite(220.0f, 358.0f, 40.0f, g.ldf(table + 0x8u));
        setState(0xA, g.ld32(saved));
        setState(0xB, g.ld32(saved + 4u));
    }
    g.st32(obj + 0x22Cu, 0);
    setColour(0xFF);
    g.st8(colour + 3u, 0xFFu);
    bindPrim(9);
    ctx->f[12] = FPU_DIV_S(FPU_MUL_S(g.ldf(0x3391ECu), asFloat(0x40490FD8u)), 180.0f);
    call(rdram, ctx, runtime, 0x26C590u, {});
    const float y = FPU_ADD_S(FPU_MUL_S(ctx->f[0], 4.0f), 350.0f);
    const float angle = FPU_ADD_S(g.ldf(0x3391ECu), FPU_MUL_S(speed, 1800.0f));
    g.stf(0x3391ECu, angle);
    if (setCC(ctx, FPU_C_LT_S(360.0f, angle)))
        g.stf(0x3391ECu, FPU_SUB_S(angle, 360.0f));
    drawSprite(228.0f, y, 24.0f, g.ldf(table + 0x8u));
    retVoid(ctx); // v0 is what the last call left
}
