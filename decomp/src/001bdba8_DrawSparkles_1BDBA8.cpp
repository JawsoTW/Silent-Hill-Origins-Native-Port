// 0x1BDBA8 DrawSparkles_1BDBA8(obj, camera): when +0x18 is set, binds the texture +0x40 (renderer 0x730FD8 +0x10:
// set(1, texture)) and draws each sparkle of the list +0x20 (next +0) as a 0.15-wide sprite at obj +0 / +4 plus the
// sparkle's +8 / +0xC with size +0x10, colour (0xB4, 0xB4, 0xB4, the alpha byte of 0x69D5D0) and the screen depth
// 1 / camera +0x80: 0x1B38A8(packet, colour, 1, ...) and 0x1B3FE0(packet, 4) on a 0x100-byte stack packet (cleared
// with 0x3124F4). The function list runs this entry on into the next functions; only this first function is
// written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1BDBA8, DrawSparkles_1BDBA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), camera = arg(ctx, 1);
    Frame f(ctx, 0x180);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0x150u, 0x140u, 0x130u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x120u), reg64(ctx, 31));
        g.stf(f.at(0x170u), ctx->f[22]);
        g.stf(f.at(0x168u), ctx->f[21]);
        g.stf(f.at(0x160u), ctx->f[20]);
    }
    if (g.ld32(obj + 0x18u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, g.ld32(0x730FD8u + 0x10u), {1, g.ld32(obj + 0x40u)});
    const float depth = FPU_DIV_S(1.0f, g.ldf(camera + 0x80u));
    const uint32_t packet = f.at(0x10u), colour = f.at(0x110u);
    call(rdram, ctx, runtime, 0x3124F4u, {packet, 0, 0x100u});
    uint32_t sparkle = g.ld32(obj + 0x20u);
    g.st32(colour, g.ld32(0x69D5D0u));
    g.st8(colour, 0xB4u);
    g.st8(colour + 2u, 0xB4u);
    g.st8(colour + 1u, 0xB4u);
    if (sparkle == 0)
    {
        ret(ctx, 0xB4u);
        return;
    }
    bool first = true;
    while (sparkle != 0)
    {
        ctx->f[12] = FPU_ADD_S(g.ldf(obj), g.ldf(sparkle + 8u));
        ctx->f[13] = FPU_ADD_S(g.ldf(obj + 4u), g.ldf(sparkle + 0xCu));
        ctx->f[14] = g.ldf(sparkle + 0x10u);
        ctx->f[15] = 1.0f;
        ctx->f[16] = g.ldf(0x730FC8u + 0x18u);
        ctx->f[17] = depth;
        ctx->f[18] = 0.0f;
        ctx->f[19] = asFloat(0x3E19999Au); // 0.15
        g.stf(f.at(0), 1.0f);
        g.stf(f.at(8u), asFloat(0x3F333333u)); // 0.7
        if (first) // a3 still holds the colour source address on the first call
            call(rdram, ctx, runtime, 0x1B38A8u, {packet, colour, 1, 0x69D5D0u});
        else
            call(rdram, ctx, runtime, 0x1B38A8u, {packet, colour, 1});
        first = false;
        call(rdram, ctx, runtime, 0x1B3FE0u, {packet, 4});
        sparkle = g.ld32(sparkle);
    }
    retVoid(ctx);
}
