// 0x1E4CC0 DrawLetterbox(width, height): sends GS sprite corners (0x1E7438(register, value); 3 = uv, 5 = xy, each
// value x | y << 16 in 1/16 pixels) for the two halves (i = 0, 1) of a bordered screen copy, after prim 0x116.
// Per half: x range from 0xA00 / 0xB00 / 0x210 stepped 0x200 / 0x400 per half, y from the height: the second half's
// strip size comes from (height - 0x180) / 8 + 0x10 and (height - 0x180 or - 0x17D) / 4 + 0x20 (divisions rounded
// toward zero, as the original's sra tricks); a third strip is added when width > 0x200. The locals live on the
// stack as in the original (it was built without optimisation): width +0, height +4, i +8, strip +0xC, h-0x180
// +0x10, h/8 base +0x14, a doubleword +0x18, sign flag +0x20, x values +0x24..+0x30. Returns 0.
// 0xE0-byte frame: return address at +0x40, fp +0x50, s7..s0 at +0x60..+0xD0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E4CC0, DrawLetterbox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0xE0);
    const auto L = [&](uint32_t o) { return f.at(o); };
    g.st32(L(4), arg(ctx, 1));
    g.st32(L(0), arg(ctx, 0));
    const uint32_t h = g.ld32(L(4));
    g.st32(L(0x10), arg(ctx, 1) - 0x180u);
    g.st32(L(0x14), h - 0x179u);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xD0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xD8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x50), s[16]);
    g.st64(f.at(0x58), s[17]);
    g.st64(f.at(0x40), reg64(ctx, 31));
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto hi = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v)) << 16); };

    gs(0u, 0x116u);
    const uint32_t nonneg = static_cast<int32_t>(g.ld32(L(0x10))) > -1 ? 1u : 0u;
    g.st32(L(0x24), 0xB00u);
    g.st32(L(0x20), nonneg);
    g.st32(L(0x2C), 0xA00u);
    g.st32(L(0x28), 0x210u);
    const uint32_t base8 = g.ld32(L(0x20)) != 0 ? g.ld32(L(0x10)) : g.ld32(L(0x14));
    g.st32(L(8), 0u);
    g.st32(L(0x30), 0xA0u);
    g.st32(L(0x14), base8);
    do
    {
        const uint32_t i = g.ld32(L(8));
        g.st32(L(0xC), 0x20u);
        uint32_t y0 = 0x40u;
        const uint32_t row = i << 6;
        if (i == 1u)
        {
            const uint32_t viaH = g.ld32(L(4)) - 0x17Du;
            g.st32(L(0xC), static_cast<uint32_t>((static_cast<int32_t>(g.ld32(L(0x14))) >> 3) + 0x10));
            const uint32_t v = g.ld32(L(0x20)) != 0 ? g.ld32(L(0x10)) : viaH;
            y0 = static_cast<uint32_t>((static_cast<int32_t>(v) >> 2) + 0x20);
        }
        const uint64_t a = hi((g.ld32(L(8)) << 10) + 0x10u);
        setReg64(ctx, 23, a);
        gs(3u, a | 0x1410u);
        const uint64_t b = hi(g.ld32(L(0x2C)));
        setReg64(ctx, 22, b);
        gs(5u, b | 0x1800u);
        const uint64_t c = hi(g.ld32(L(0x28)));
        setReg64(ctx, 21, c);
        g.st64(L(0x18), c | 0x1C10u);
        const uint64_t c1810 = c | 0x1810u;
        setReg64(ctx, 17, c1810);
        gs(3u, c1810);
        const uint64_t d = hi(g.ld32(L(0x24)));
        const uint64_t d1A00 = d | 0x1A00u, d1C00 = d | 0x1C00u;
        setReg64(ctx, 20, d);
        setReg64(ctx, 16, d1A00);
        setReg64(ctx, 30, d1C00);
        gs(5u, d1A00);
        gs(3u, a | 0x1810u);
        gs(5u, b | 0x1A00u);
        gs(3u, g.ld64(L(0x18)));
        gs(5u, d1C00);
        gs(3u, c | 0x1410u);
        gs(5u, d | 0x1800u);
        const uint64_t e = hi(((row + y0) << 4) + 0x10u);
        setReg64(ctx, 19, e);
        gs(3u, e | 0x1810u);
        const uint64_t k = hi((g.ld32(L(0x30)) + g.ld32(L(0xC))) << 4);
        setReg64(ctx, 18, k);
        gs(5u, k | 0x1A00u);
        gs(3u, c1810);
        gs(5u, d1A00);
        gs(3u, e | 0x1C10u);
        gs(5u, k | 0x1C00u);
        if (static_cast<int32_t>(g.ld32(L(0))) >= 0x201)
        {
            gs(3u, a | 0x1C10u);
            gs(5u, b | 0x1C00u);
            gs(3u, c | 0x1E10u);
            gs(5u, d | 0x1D00u);
            gs(3u, g.ld64(L(0x18)));
            gs(5u, d1C00);
            gs(3u, e | 0x1E10u);
            gs(5u, k | 0x1D00u);
        }
        g.st32(L(8), g.ld32(L(8)) + 1u);
        g.st32(L(0x24), g.ld32(L(0x24)) + 0x200u);
        g.st32(L(0x28), g.ld32(L(0x28)) + 0x400u);
        g.st32(L(0x2C), g.ld32(L(0x2C)) + 0x200u);
        g.st32(L(0x30), g.ld32(L(0x30)) + 0x20u);
    } while (static_cast<int32_t>(g.ld32(L(8))) < 2);
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    setReg64(ctx, 31, g.ldu64(f.at(0x40)));
    ret(ctx, 0u);
}
