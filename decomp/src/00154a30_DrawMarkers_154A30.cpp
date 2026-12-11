// 0x154A30 DrawMarkers_154A30(obj, f12 = alpha): builds a cleared 0x100-byte draw block at sp+0x10 (memset
// (0x3124F4)) and the colour {0xDB, 0xBD, 0x6A, obj+0xEF} at sp+0x110, submits obj+0xF8 (Submit_1B4010 (0x1B4010)),
// then draws three 9 x 13 markers with func_1B38A8 (0x1B38A8)(block, colour, 0) (f12-f19 = x, y, 9, 13, the word
// 0x730FE0, alpha, 0, 0; 1.0 at sp+0 / sp+8): at (obj+0xD4, the word 0x6BF038), at (obj+0xD8, 0x6BF038) turned by
// pi, and at (the word 0x6BF044, obj+0xD0) turned by pi/2 (func_1B3490 (0x1B3490)(block, 0) with f12 = the angle),
// each flushed with CallHook730FF8_4 (0x1B3FE0)(block, 4).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x154A30, DrawMarkers_154A30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float alpha = ctx->f[12];
    const Frame frame(ctx, 0x1C0);
    const uint32_t block = frame.at(0x10), colour = frame.at(0x110), bytes = frame.at(0x120);
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0, 0x100});
    call(rdram, ctx, runtime, 0x3124F4u, {bytes, 0, 4});
    const uint8_t a = g.ld8(obj + 0xEF);
    g.st8(bytes + 1, 0xBD);
    g.st8(bytes + 0, 0xDB);
    g.st8(bytes + 3, a);
    g.st8(bytes + 2, 0x6A);
    const uint32_t texture = g.ld32(obj + 0xF8);
    g.st32(colour, g.ld32(bytes));
    call(rdram, ctx, runtime, 0x1B4010u, {texture});
    const auto marker = [&](uint32_t xAt, uint32_t yAt) {
        ctx->f[12] = g.ldf(xAt);
        ctx->f[13] = g.ldf(yAt);
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[14] = 9.0f;
        ctx->f[15] = 13.0f;
        ctx->f[17] = alpha;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        g.stf(frame.at(0), 1.0f);
        g.stf(frame.at(8), 1.0f);
        call(rdram, ctx, runtime, 0x1B38A8u, {block, colour, 0});
    };
    const auto turn = [&](uint32_t angle) {
        ctx->f[12] = fbits(angle);
        ctx->f[13] = 0.0f;
        ctx->f[14] = 0.0f;
        call(rdram, ctx, runtime, 0x1B3490u, {block, 0});
    };
    marker(obj + 0xD4, 0x6BF038u);
    call(rdram, ctx, runtime, 0x1B3FE0u, {block, 4});
    marker(obj + 0xD8, 0x6BF038u);
    turn(0x40490FDAu); // pi
    call(rdram, ctx, runtime, 0x1B3FE0u, {block, 4});
    marker(0x6BF044u, obj + 0xD0);
    turn(0x3FC90FDAu); // pi / 2
    (static_cast<void>(call(rdram, ctx, runtime, 0x1B3FE0u, {block, 4})), retVoid(ctx));
}
