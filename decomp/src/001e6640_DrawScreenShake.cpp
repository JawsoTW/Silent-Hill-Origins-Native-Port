// 0x1E6640 DrawScreenShake(size, frame): n = 0x168A50(); n <= 0: returns 0x29. Else the strength s = n * 0x29 >>
// 10, and through 0x1E7438(register, value) after 0x1E73E8(1): the frame register 0x4C (frame's upper bits with
// the base of the saved 0x6B34C0), 0x18 0, scissor 0x40, 0x4E saved frame | 1 << 32, alpha 0x44, 0x47, 0x14 0x261,
// tex0 6 from frame's base, prim 0x116, colour 0x80808080, then size+0 / 32 strips copying the screen at half
// height; then two random offsets (0x281D28() & 0x3FF, squared twice >> 10, * s >> 10: dx, and 0x1C0 - dy), prim
// 0x156, alpha 0x44, tex0 from the saved base, 0x4C frame, colour 0x50808080 and the strips again shifted by
// (dx, dy) * 8. Puts back 0x18 / 0x42 / 0x4C from 0x6B34D8 / 0x6B3500 / 0x6B34C8 and ends with 0x1E7280(0), whose
// v0 is returned. (Strip counts are size+0 / 32 rounded toward zero.)
// 0xA0-byte frame: return address at +0, fp +0x10, s7..s0 at +0x20..+0x90.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E6640, DrawScreenShake, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0);
    const uint64_t frame = reg64(ctx, 5);
    Frame f(ctx, 0xA0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), s[16]);
    g.st64(f.at(0x18), s[17]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 22, size);
    setReg64(ctx, 23, frame);
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto x64 = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    // size+0 / 32, rounded toward zero; a0 is left as the width at the first test, as the sign flag at the others
    const auto strips = [&](bool first)
    {
        const int32_t w = static_cast<int32_t>(g.ld32(size));
        setReg(ctx, 4, first ? static_cast<uint32_t>(w) : (w > -1 ? 1u : 0u));
        return (w > -1 ? w : w + 0x1F) >> 5;
    };
    const auto mul32 = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) * static_cast<uint32_t>(b)); };
    const auto shake = [&](int32_t strength)
    {
        call(rdram, ctx, runtime, 0x281D28u);
        int32_t v = static_cast<int32_t>(reg(ctx, 2) & 0x3FFu);
        v = mul32(v, v) >> 10;
        v = mul32(v, v) >> 10;
        return mul32(v, strength) >> 10;
    };

    call(rdram, ctx, runtime, 0x168A50u);
    const int32_t n = static_cast<int32_t>(reg(ctx, 2));
    if (n <= 0)
    {
        std::memcpy(&ctx->r[16], s, 16 * 8);
        std::memcpy(&ctx->r[30], s + 16, 16);
        setReg64(ctx, 31, g.ldu64(f.at(0)));
        ret(ctx, 0x29u);
        return;
    }
    const int32_t strength = mul32(n, 0x29) >> 10;
    setReg64(ctx, 21, x64(static_cast<uint32_t>(strength)));
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x4Cu, (frame & ~0x1FFull) | (g.ld64(0x6B34C0u) & 0x1FFu));
    gs(0x18u, 0u);
    gs(0x40u, ((0xE000ull << 31) | 0x8000u) << 10);
    gs(0x4Eu, g.ld64(0x6B34C0u) | 0x100000000ull);
    gs(0x42u, 0x44u);
    gs(0x47u, 0x30002u);
    gs(0x14u, 0x261u);
    const uint64_t tex0 = ((0x9900ull << 16) | 0x8000u) << 2;
    gs(6u, ((frame & 0x1FFu) << 5) | tex0);
    gs(0x47u, 0x30002u);
    gs(0u, 0x116u);
    gs(1u, 0x80808080u);
    int32_t i = 0;
    if (strips(true) > 0)
    {
        uint32_t u = 7u, u2 = 0x207u, x2 = 0x200u;
        do
        {
            const uint32_t x = static_cast<uint32_t>(i) << 9;
            ++i;
            gs(3u, u | 0x70000u);
            u += 0x200u;
            gs(5u, x64(x));
            gs(3u, u2 | 0x1C070000u);
            u2 += 0x200u;
            gs(5u, x2 | 0xE000000u);
            x2 += 0x200u;
        } while (i < strips(false));
    }

    setReg64(ctx, 16, 0u);
    const int32_t dx = shake(strength);
    setReg64(ctx, 18, x64(static_cast<uint32_t>(dx)));
    const int32_t dy = 0x1C0 - shake(strength);
    setReg64(ctx, 17, x64(static_cast<uint32_t>(dy)));
    setReg(ctx, 6, 0x1C0u);
    gs(0u, 0x156u);
    gs(0x42u, 0x44u);
    gs(6u, ((g.ld64(0x6B34C0u) & 0x1FFu) << 5) | tex0);
    gs(0x4Cu, frame);
    gs(1u, 0x50808080u);
    int32_t k = 0;
    if (strips(true) > 0)
    {
        const uint64_t yA = x64(static_cast<uint32_t>(dx) << 3) << 16, yB = x64(static_cast<uint32_t>(dy) << 3) << 16;
        uint32_t u = 7u, u2 = 0x207u, x2 = 0x200u;
        do
        {
            gs(3u, u | yA);
            u += 0x200u;
            const uint32_t x = static_cast<uint32_t>(k) << 9;
            ++k;
            gs(5u, x64(x));
            gs(3u, u2 | yB);
            u2 += 0x200u;
            gs(5u, x2 | 0x1C000000u);
            x2 += 0x200u;
        } while (k < strips(false));
    }
    gs(0x18u, g.ld64(0x6B34D8u));
    gs(0x42u, g.ld64(0x6B3500u));
    gs(0x4Cu, g.ld64(0x6B34C8u));
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
