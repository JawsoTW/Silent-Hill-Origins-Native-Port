// 0x1E69C8 SendNoiseFx(fx): sends a GS register list through 0x1E7438(register, 64-bit value) for a full-screen
// noise / flash effect. Four random numbers from 0x281D28 (each & 0x7FF): the first two are the draw offset kept
// at fx+8 / fx+0xC, the last two the offset of the second pass. Registers sent: 0x42 alpha (fx+0x24 byte / 7 in
// the high word, 0x64), 0x47 0x30002, 0x14 0x241, 6 tex0 (fx+0x18 high, fx+0x1C low), 8 0, 0 prim 0x156, 1 rgbaq
// from the 7-bit colour parts of fx+0x20 | 0x80000000, then two corners (3 / 5) of a 0x2000 x 0x1C00 rectangle at
// the offset. When fx+0x14 > 0: a second pass with alpha min(fx+0x14 >> 8, 0x80), colour 0x805A5A5A, the same
// rectangle, then alpha / 4 over a 0x1000 x 0xE00 rectangle at the second offset. v0 = the last call's, or the
// fx+0x14 word when there is no second pass.
// 0x60-byte frame: return address at +0, s4 +0x10, s3 +0x20, s2 +0x30, s1 +0x40, s0 +0x50.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E69C8, SendNoiseFx, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0);
    Frame f(ctx, 0x60);
    uint64_t s[10];
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(f.at(0x50), s[0]);
    g.st64(f.at(0x58), s[1]);
    for (int i = 1; i < 5; ++i)
    {
        g.st64(f.at(0x50u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x58u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 17, fx);
    setReg(ctx, 18, 0x64u);
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto lw = [&](uint32_t a) { return static_cast<uint64_t>(sext(g.ld32(a))); };
    const auto rect = [&]()
    {
        gs(3u, lw(fx + 8u) | (lw(fx + 0xCu) << 16));
        gs(5u, 0u);
        const uint64_t x = static_cast<uint64_t>(sext(g.ld32(fx + 8u) + 0x2000u));
        const uint64_t y = static_cast<uint64_t>(sext(g.ld32(fx + 0xCu) + 0x1C00u));
        gs(3u, x | (y << 16));
        gs(5u, 0x1C002000u);
    };

    call(rdram, ctx, runtime, 0x281D28u);
    g.st32(fx + 8u, reg(ctx, 2) & 0x7FFu);
    call(rdram, ctx, runtime, 0x281D28u);
    g.st32(fx + 0xCu, reg(ctx, 2) & 0x7FFu);
    call(rdram, ctx, runtime, 0x281D28u);
    const uint64_t x2 = reg(ctx, 2) & 0x7FFu;
    setReg64(ctx, 20, x2);
    call(rdram, ctx, runtime, 0x281D28u);
    const uint64_t y2 = reg(ctx, 2) & 0x7FFu;
    setReg64(ctx, 19, y2);

    setReg(ctx, 2, 7u);
    gs(0x42u, (static_cast<uint64_t>(g.ld8(fx + 0x24u) / 7u) << 32) | 0x64u);
    gs(0x47u, 0x30002u);
    gs(0x14u, 0x241u);
    const auto tex0 = [&]() { return (static_cast<uint64_t>(g.ld32(fx + 0x18u)) << 32) | g.ld32(fx + 0x1Cu); };
    gs(6u, tex0());
    gs(8u, 0u);
    gs(0u, 0x156u);
    const uint32_t c = g.ld32(fx + 0x20u);
    setReg64(ctx, 6, 0x80000000ull);
    gs(1u, ((c >> 1) & 0x7Fu) | (static_cast<uint64_t>((c >> 9) & 0x7Fu) << 8) |
               (static_cast<uint64_t>((c >> 17) & 0x7Fu) << 16) | 0x80000000ull);
    rect();
    const uint32_t level = g.ld32(fx + 0x14u);
    if (static_cast<int32_t>(level) <= 0)
        setReg(ctx, 2, level); // v0 keeps the word the branch tested
    else
    {
        gs(6u, tex0());
        int32_t alpha = static_cast<int32_t>(g.ld32(fx + 0x14u)) >> 8;
        if (alpha >= 0x81)
            alpha = 0x80;
        gs(0x42u, (static_cast<uint64_t>(static_cast<int64_t>(alpha)) << 32) | 0x64u);
        gs(0x47u, 0x30002u);
        gs(0x14u, 0x241u);
        gs(0u, 0x156u);
        gs(1u, 0x805A5A5Au);
        rect();
        alpha >>= 2;
        setReg64(ctx, 16, static_cast<uint64_t>(static_cast<int64_t>(alpha)) << 32);
        gs(0x42u, (static_cast<uint64_t>(static_cast<int64_t>(alpha)) << 32) | 0x64u);
        gs(3u, x2 | (y2 << 16));
        gs(5u, 0u);
        gs(3u, (x2 + 0x1000u) | ((y2 + 0xE00u) << 16));
        gs(5u, 0x1C002000u);
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
