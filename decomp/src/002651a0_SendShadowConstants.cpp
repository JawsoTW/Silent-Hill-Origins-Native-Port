// 0x2651A0 SendShadowConstants(xy, zw): copies the shadow state's paired points (G = 0x7063B0: half the count at
// G+0x764, walked forward from G+0x738 and backward from G+0x73C, 0x18 apart) into two arrays: words 1..2 of each to
// xy, words 3..4 to zw. Then, when 0x22EF58(0, 12) gives room (else the assert 0x313C28 at line 0xF3), writes a
// VIF header and ten qwords at the packet pointer (0x6B412C): {object +0x70, G+0x740, G+0x6F8, G+0x744}, the
// object's (G+0x728) four planes (+0, +0x18, +0x30, +0x48) scaled by 1 (0.50235 with +0x68 set) and 0.50235 in
// w, their pairs (+0x10, +0x28, +0x40, +0x58) with zeroes, then G+0x74C / +0x750 / +0x75C / +0x760. Returns 1.
// 0x30-byte frame: the qword being built +0, ra +0x10, s0 +0x20.
// PS2RECOMP-QUIRK: float results round to nearest here, as the recompiled build does; the PS2 FPU truncates
// (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x2651A0, SendShadowConstants, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t xy = reg(ctx, 4), zw = reg(ctx, 5);
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(f.at(0x20u), s0[0]);
    g.st64(f.at(0x28u), s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x10u), ra);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s0, sizeof s0);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, 1);
        retVoid(ctx);
    };
    const uint32_t G = 0x7063B0u;
    uint32_t front = g.ld32(G + 0x738u), back = g.ld32(G + 0x73Cu); // a3, a2
    uint32_t i = 0; // t0
    for (; static_cast<int32_t>(i) < (static_cast<int32_t>(g.ld32(G + 0x764u)) >> 1); ++i)
    {
        g.st32(xy, g.ld32(front + 4u));
        g.st32(xy + 4u, g.ld32(front + 8u));
        g.st32(zw, g.ld32(front + 0xCu));
        g.st32(zw + 4u, g.ld32(front + 0x10u));
        g.st32(xy + 8u, g.ld32(back + 4u));
        g.st32(xy + 0xCu, g.ld32(back + 8u));
        g.st32(zw + 8u, g.ld32(back + 0xCu));
        ctx->f[0] = g.ldf(back + 0x10u);
        g.st32(zw + 0xCu, g.ld32(back + 0x10u));
        xy += 0x10u;
        zw += 0x10u;
        front += 0x18u;
        back -= 0x18u;
    }
    setReg(ctx, 6, back);
    setReg(ctx, 7, front);
    setReg(ctx, 8, i);
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0xC);
    if (call(rdram, ctx, runtime, 0x22EF58u), reg64(ctx, 2) == 0)
    {
        setReg(ctx, 4, 0x6AB990u);
        setReg(ctx, 5, 0x6AB9B0u);
        setReg(ctx, 6, 0xF3);
        call(rdram, ctx, runtime, 0x313C28u);
        return finish();
    }
    const auto put = [&](uint32_t at, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3) { // built on the stack
        g.st32(sp, w0);
        g.st32(sp + 4u, w1);
        g.st32(sp + 8u, w2);
        g.st32(sp + 0xCu, w3);
        g.st64(at, g.ld64(sp));
        g.st64(at + 8u, g.ld64(sp + 8u));
    };
    const auto bits = [](float x) { return std::bit_cast<uint32_t>(x); };
    uint32_t p = g.ld32(0x6B412Cu);
    g.st64(p, 0x1000000Aull); // STCYCL / UNPACK header
    g.st64(p + 8u, 0x6C0A03CF01000101ull);
    p += 0x10u;
    g.st32(0x6B412Cu, p);
    const auto object = [&]() { return g.ld32(G + 0x728u); };
    put(p, g.ld32(object() + 0x70u), g.ld32(G + 0x740u), g.ld32(G + 0x6F8u), g.ld32(G + 0x744u));
    g.st32(0x6B412Cu, p + 0x10u);
    const float half = std::bit_cast<float>(0x3F009A34u);
    const float scale = g.ld32(object() + 0x68u) != 0 ? half : 1.0f;
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t plane = object() + k * 0x18u;
        put(p + 0x10u + k * 0x10u, bits(mul_s(g.ldf(plane), scale)), bits(mul_s(g.ldf(plane + 4u), scale)),
            bits(mul_s(g.ldf(plane + 8u), scale)), bits(mul_s(g.ldf(plane + 0xCu), half)));
        g.st32(0x6B412Cu, p + 0x20u + k * 0x10u);
    }
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t pair = object() + 0x10u + k * 0x18u;
        put(p + 0x50u + k * 0x10u, g.ld32(pair), g.ld32(pair + 4u), 0, 0);
        g.st32(0x6B412Cu, p + 0x60u + k * 0x10u);
    }
    put(p + 0x90u, g.ld32(G + 0x74Cu), g.ld32(G + 0x750u), g.ld32(G + 0x75Cu), g.ld32(G + 0x760u));
    g.st32(0x6B412Cu, p + 0xA0u);
    ctx->f[0] = g.ldf(G + 0x750u);
    ctx->f[1] = g.ldf(G + 0x75Cu);
    ctx->f[2] = g.ldf(G + 0x74Cu);
    ctx->f[3] = g.ldf(G + 0x760u);
    setReg(ctx, 1, 0x6B0000u);
    setReg(ctx, 4, p);
    setReg(ctx, 5, G);
    setReg(ctx, 3, object());
    finish();
}
