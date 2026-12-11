// 0x265CE0 SendShadowConstantsStrips(xy, zw): as 0x2651A0 for the shadow's strips. The points (G = 0x7063B0,
// from G+0x738, 0x18 apart) are copied in runs (G+0x768 of them) of 40, the run's last point copied again and
// starting the next run, then the rest of the G+0x764 points (0x28 fewer per run); words 1..2 of each to xy,
// words 3..5 to zw. Then, when 0x22EF58(0, 11) gives room (else the assert
// 0x313C28 at line 0x10A), the VIF header and nine qwords at the packet pointer (0x6B412C), as 0x2651A0 without
// its last. Returns 1.
// 0x30-byte frame: the qword being built +0, ra +0x10, s0 +0x20.
// PS2RECOMP-QUIRK: float results round to nearest here, as the recompiled build does; the PS2 FPU truncates
// (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x265CE0, SendShadowConstantsStrips, ps2x_decomp::Calls)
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
    uint32_t from = g.ld32(G + 0x738u), rest = g.ld32(G + 0x764u); // a2, a3
    const auto copy = [&](uint32_t point) {
        g.st32(xy, g.ld32(point + 4u));
        g.st32(xy + 4u, g.ld32(point + 8u));
        g.st32(zw, g.ld32(point + 0xCu));
        g.st32(zw + 4u, g.ld32(point + 0x10u));
        ctx->f[0] = g.ldf(point + 0x14u);
        g.st32(zw + 8u, g.ld32(point + 0x14u));
        xy += 8u;
        zw += 0xCu;
    };
    uint32_t runs = 0; // t0
    if (static_cast<int32_t>(g.ld32(G + 0x768u)) > 0)
    {
        setReg(ctx, 9, G);
        do
        {
            rest -= 0x28u;
            for (int k = 0; k < 0x27; ++k, from += 0x18u)
                copy(from);
            copy(from); // the run's last point, again the next run's first
            ++runs;
        } while (static_cast<int32_t>(runs) < static_cast<int32_t>(g.ld32(G + 0x768u)));
    }
    setReg(ctx, 3, rest);
    if (static_cast<int32_t>(rest) > 0)
    {
        for (uint32_t k = rest; k != 0; --k, from += 0x18u)
            copy(from);
        setReg(ctx, 3, 0);
    }
    setReg(ctx, 6, from);
    setReg(ctx, 7, rest);
    setReg(ctx, 8, runs);
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0xB);
    if (call(rdram, ctx, runtime, 0x22EF58u), reg64(ctx, 2) == 0)
    {
        setReg(ctx, 4, 0x6ABA08u);
        setReg(ctx, 5, 0x6ABA28u);
        setReg(ctx, 6, 0x10A);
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
    g.st64(p, 0x10000009ull); // STCYCL / UNPACK header
    g.st64(p + 8u, 0x6C0903CF01000101ull);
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
    ctx->f[0] = g.ldf(object() + 0x58u);
    ctx->f[1] = g.ldf(object() + 0x5Cu);
    ctx->f[2] = half;
    ctx->f[3] = scale;
    setReg(ctx, 1, 0x6B0000u);
    setReg(ctx, 4, p);
    setReg(ctx, 5, G);
    setReg(ctx, 3, object());
    finish();
}
