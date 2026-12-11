// 0x1B9930 DrawFlash_1B9930(obj, f12 t): saves render states 9, 2, 0xE, 6, 8, 0xC, 7 through the renderer table at
// 0x730FD8 (+0x14 = get, +0x10 = set), sets 9 = 2, 2 = 3, 0xE = 0, 6 = 0, 8 = 0, 0xC = 1, 7 = 2, 0xA = 5, 0xB = 6,
// 1 = 0; builds the quad +0x150 with 0x1B38A8(quad, colour, 0, f12-f15 = the rectangle +0..+0xC, f16 = *0x730FE0,
// f17 = t, f18 = f19 = 0; stack words 1.0) from a black colour whose alpha is (int)(+0x253 * +0x284), draws it
// (0x1B3FE0(quad, 4)) and puts back states 2, 0xE, 6, 8, 0xC, 7 (not 9).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B9930, DrawFlash_1B9930, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t = ctx->f[12];
    Frame f(ctx, 0xA0);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x80u, 0x70u, 0x60u, 0x50u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x40u), reg64(ctx, 31));
        g.stf(f.at(0x90u), ctx->f[20]);
    }
    const uint32_t table = 0x730FD8u, quad = obj + 0x150u;
    auto set = [&](uint32_t state, uint32_t value) { call(rdram, ctx, runtime, g.ld32(table + 0x10u), {state, value}); };
    const uint32_t saved[7] = {9u, 2u, 0xEu, 6u, 8u, 0xCu, 7u};
    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, g.ld32(table + 0x14u), {saved[k], f.at(0x20u + k * 4u)});
    const uint32_t values[10][2] = {{9u, 2u}, {2u, 3u}, {0xEu, 0}, {6u, 0}, {8u, 0}, {0xCu, 1u}, {7u, 2u}, {0xAu, 5u}, {0xBu, 6u}, {1u, 0}};
    for (const auto &v : values)
        set(v[0], v[1]);
    const uint32_t colour = f.at(0x10u);
    call(rdram, ctx, runtime, 0x3124F4u, {colour, 0, 4u});
    const float alpha = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(g.ld8(obj + 0x253u))), g.ldf(obj + 0x284u));
    ctx->f[17] = t;
    ctx->f[15] = g.ldf(obj + 0xCu);
    ctx->f[12] = g.ldf(obj);
    ctx->f[13] = g.ldf(obj + 4u);
    ctx->f[14] = g.ldf(obj + 8u);
    ctx->f[16] = g.ldf(table + 8u);
    g.stf(f.at(8u), 1.0f);
    g.stf(f.at(0), 1.0f);
    const int32_t a = cvtWS(alpha);
    ctx->f[0] = alpha;
    std::memcpy(&ctx->f[1], &a, 4);
    ctx->f[18] = 0.0f;
    g.st8(colour + 3u, static_cast<uint8_t>(a));
    ctx->f[19] = 0.0f;
    call(rdram, ctx, runtime, 0x1B38A8u, {quad, colour, 0});
    call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4u});
    for (uint32_t k = 1; k < 7; ++k)
        set(saved[k], g.ld32(f.at(0x20u + k * 4u)));
    retVoid(ctx);
}
