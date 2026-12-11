// 0x1E5A80 DrawScreenSplit(screen, a1, amount, colour): pulls the screen apart. 0x246A20(screen+8) and
// 0x246AF8(screen+8, 0) first; then q = amount * 0x1C0 / 17 (the vertical shift) and h = q * 0.857 (0.643 when
// the word at (0x33830C)+0x198 is set) as an int (the horizontal shift), and sends through 0x1E7438(register,
// value), after 0x1E73E8(1): 0x18 0, the scissor 0x40 from screen+0 / +4, the saved frame register 0x6B34C0 | 1 << 32,
// alpha 0x44, 0x47 0x30002, prim 0x156, colour 1 = the colour's four bytes halved, then the uv (3) / xy (5) corners
// of eight sprites copying the four screen quarters shifted by h and q, and puts back 0x18 / 0x42 from 0x6B34D8 /
// 0x6B3500 and ends with 0x1E7280(0), whose v0 is returned.
// 0x90-byte frame: colour at +0, return address +0x10, s6 +0x20, s5 +0x30, s4..s0 at +0x40..+0x80.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E5A80, DrawScreenSplit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t screen = arg(ctx, 0), amount = arg(ctx, 2);
    Frame f(ctx, 0x90);
    uint64_t s[14];
    std::memcpy(s, &ctx->r[16], sizeof s);
    const uint32_t slotOff[7] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(slotOff[i]), s[2 * i]);
        g.st64(f.at(slotOff[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(0), arg(ctx, 3));
    setReg64(ctx, 17, amount);
    setReg64(ctx, 20, screen);
    call(rdram, ctx, runtime, 0x246A20u, {g.ld32(screen + 8u)});
    call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(screen + 8u), 0u});
    const auto gs = [&](uint32_t r, uint64_t v)
    {
        setReg64(ctx, 5, v);
        call(rdram, ctx, runtime, 0x1E7438u, {r});
    };
    const auto x64 = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };

    const float ratio = g.ld32(g.ld32(0x33830Cu) + 0x198u) != 0 ? fbits(0x3F24924Au) : fbits(0x3F5B6DB7u);
    const int32_t q = static_cast<int32_t>(amount * 0x1C0u) / 17;
    const int32_t hshift = cvtws(mul_s(cvtsw(q), ratio));
    const uint64_t qy = x64(static_cast<uint32_t>(q)) << 16;
    const uint64_t y2 = x64(0x1C00u - static_cast<uint32_t>(q)) << 16;
    const uint64_t hx = x64(static_cast<uint32_t>(hshift));
    const uint64_t hx2 = x64(0x2000u - static_cast<uint32_t>(hshift));
    setReg64(ctx, 16, x64(static_cast<uint32_t>(q)));
    setReg64(ctx, 17, x64(0x1C00u - static_cast<uint32_t>(q)));
    setReg64(ctx, 18, hx);
    setReg64(ctx, 19, hx2);
    setReg(ctx, 21, 0x2000u);
    setReg(ctx, 22, 0x1C000000u);
    setReg(ctx, 2, 0x11u);
    call(rdram, ctx, runtime, 0x1E73E8u, {1u});
    gs(0x18u, 0u);
    gs(0x40u, (x64(g.ld32(screen)) << 16) | (x64(g.ld32(screen + 4u)) << 48));
    gs(0x4Eu, g.ld64(0x6B34C0u) | 0x100000000ull);
    gs(0x42u, 0x44u);
    gs(0x47u, 0x30002u);
    gs(0u, 0x156u);
    const uint64_t c0 = g.ld8(f.at(0)), c1 = g.ld8(f.at(1)), c2 = g.ld8(f.at(2)), c3 = g.ld8(f.at(3));
    const uint64_t a2 = (c3 >> 1) << 24;
    setReg64(ctx, 6, a2);
    gs(1u, (c0 >> 1) | ((c1 >> 1) << 8) | ((c2 >> 1) << 16) | a2);
    const uint64_t s4 = hx2 | qy;
    gs(3u, 0u);
    gs(5u, 0u);
    gs(3u, 0x800080u);
    gs(5u, hx | qy);
    gs(3u, 0x80u);
    gs(5u, hx);
    gs(3u, 0x800080u);
    gs(5u, s4);
    gs(3u, 0x80u);
    gs(5u, hx2);
    gs(3u, 0x800100u);
    gs(5u, qy | 0x2000u);
    gs(3u, 0x800000u);
    gs(5u, qy);
    gs(3u, 0x800080u);
    const uint64_t s0 = hx | y2;
    gs(5u, s0);
    gs(3u, 0x800080u);
    gs(5u, s4);
    gs(3u, 0x800100u);
    gs(5u, y2 | 0x2000u);
    gs(3u, 0x800000u);
    gs(5u, y2);
    gs(3u, 0x1000080u);
    gs(5u, hx | 0x1C000000u);
    gs(3u, 0x800080u);
    gs(5u, s0);
    gs(3u, 0x1000080u);
    gs(5u, hx2 | 0x1C000000u);
    gs(3u, 0x800080u);
    gs(5u, hx2 | y2);
    gs(3u, 0x1000100u);
    gs(5u, 0x1C002000u);
    gs(0x18u, g.ld64(0x6B34D8u));
    gs(0x42u, g.ld64(0x6B3500u));
    call(rdram, ctx, runtime, 0x1E7280u, {0u});
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0x10)));
    retVoid(ctx);
}
