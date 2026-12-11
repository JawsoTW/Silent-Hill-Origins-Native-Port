// 0x1E7458 DrawScreenStrips(size, mode): copies the frame buffer back onto itself as 32-pixel-wide sprite strips
// through GS registers sent with 0x1E7438(register, 64-bit value), after 0x1E73E8(1) starts the packet:
// 0x18 0; 0x40 the scissor from size (width +0 << 16, height +4 << 48); 0x4E the saved frame register at
// 0x6B34C0 | 1 << 32; 0x47 0x30002; 6 tex0 (width / 64 << 14, base 0x6B34C8 & 0x1FF << 5, 0x664000000); 0x14 0x201;
// by mode: 0 prim 0x156 + alpha 0x89, 1 prim 0x156 + alpha 0x80000000A9, 2 prim 0x146 + alpha 0x98, else nothing;
// 1 colour 0x80808080; then width / 32 strips (two corner pairs each: uv 3/5 then xy 3/5, heights from +4 << 4).
// Then puts back 0x18 / 0x42 / 0x40 / 0x4E from 0x6B34D8 / 0x6B3500 / 0x6B34E0 / 0x6B34C0 and ends with
// 0x1E7280(0), whose v0 is returned. Divisions round toward zero as the original's.
// 0xA0-byte frame: return address at +0, fp +0x10, s7..s0 at +0x20..+0x90.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E7458, DrawScreenStrips, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0);
    const int64_t mode = static_cast<int64_t>(reg64(ctx, 5));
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
    setReg64(ctx, 18, size);
    setReg64(ctx, 17, static_cast<uint64_t>(mode));
    setReg(ctx, 16, 0x6B0000u);
    setReg(ctx, 30, 0x6B0000u);
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto lw = [&](uint32_t a) { return static_cast<uint64_t>(sext(g.ld32(a))); };
    const auto divTrunc = [](uint32_t w, int sh, uint32_t add) // (w < 0 ? w + add : w) >> sh, as 32-bit
    {
        const int32_t v = static_cast<int32_t>(static_cast<int32_t>(w) > -1 ? w : w + add);
        return v >> sh;
    };

    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x18u, 0u);
    gs(0x40u, (lw(size) << 16) | (lw(size + 4u) << 48));
    gs(0x4Eu, g.ld64(0x6B34C0u) | 0x100000000ull);
    gs(0x47u, 0x30002u);
    const int32_t pages = divTrunc(g.ld32(size), 6, 0x3Fu);
    gs(6u, ((g.ld64(0x6B34C8u) & 0x1FFu) << 5) | (static_cast<uint64_t>(static_cast<int64_t>(pages)) << 14) |
               0x664000000ull);
    gs(0x14u, 0x201u);
    setReg(ctx, 4, 0u);
    if (mode == 1)
    {
        gs(0u, 0x156u);
        gs(0x42u, 0x80000000A9ull);
    }
    else if (mode < 2)
    {
        if (mode == 0)
        {
            gs(0u, 0x156u);
            gs(0x42u, 0x89u);
        }
    }
    else if (mode == 2)
    {
        gs(0u, 0x146u);
        gs(0x42u, 0x98u);
    }
    gs(1u, 0x80808080u);

    int32_t i = 0;
    if (divTrunc(g.ld32(size), 5, 0x1Fu) > 0)
    {
        uint32_t u = 8u, x = 0x208u, x0 = 0x200u;
        do
        {
            const uint32_t u0 = static_cast<uint32_t>(i) << 9;
            gs(3u, u | 0x80000u);
            ++i;
            gs(5u, static_cast<uint64_t>(sext(u0)));
            u += 0x200u;
            gs(3u, x | (static_cast<uint64_t>(sext((g.ld32(size + 4u) << 4) + 8u)) << 16));
            x += 0x200u;
            gs(5u, x0 | (static_cast<uint64_t>(sext(g.ld32(size + 4u) << 4)) << 16));
            x0 += 0x200u;
        } while (i < divTrunc(g.ld32(size), 5, 0x1Fu));
    }
    gs(0x18u, g.ld64(0x6B34D8u));
    gs(0x42u, g.ld64(0x6B3500u));
    gs(0x40u, g.ld64(0x6B34E0u));
    gs(0x4Eu, g.ld64(0x6B34C0u));
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
