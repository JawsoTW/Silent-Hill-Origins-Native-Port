// 0x1CB308 ResetWaveMenu(menu): resets a menu of five waves. After UpdateFlag14From17E428 it centres the range +0x260
// when present (SetRange256Mid), clears the owner's (+0x44) words +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0, and
// clears 0x8C bytes at +0x2C4 and at +0x350. Each wave (0x1C bytes from +0x350) gets phase 0 (+0x350, +0x354), two
// random speeds 0.6 + (rand() % 100) / 1000 (+0x360) and 0.2 + (rand() % 100) / 1000 (+0x364), and their
// inverses (+0x358, +0x35C). Then +0x268 = 0, +0x26C = 1, +0x290 = 0, +0x270 = 0, the five words +0x274.. = 0, each
// wave's +0x2D8 = -136 and +0x2A0 = 4.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1CB308, ResetWaveMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0xE0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0xA0}, {17, 0x90}, {18, 0x80}, {19, 0x70}, {20, 0x60}, {21, 0x50}, {22, 0x40}, {23, 0x30}, {30, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    static const struct { int reg; uint32_t at; } fsaves[] = {{24, 0xD0}, {23, 0xC8}, {22, 0xC0}, {21, 0xB8}, {20, 0xB0}};
    for (const auto &s : fsaves)
        g.stf(frame.at(s.at), ctx->f[s.reg]);
    setReg(ctx, 16, menu);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    // EE div: quotient in lo, remainder in hi (sign-extended)
    const auto divide = [ctx](uint32_t a, uint32_t b) {
        const int32_t x = static_cast<int32_t>(a), y = static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(x / y));
        ctx->hi = sext(static_cast<uint32_t>(x % y));
        return static_cast<uint32_t>(x % y);
    };

    callAt(0x1AEF80u); // UpdateFlag14From17E428(menu)
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    setReg(ctx, 2, menu + 0x354u);
    if (range != 0)
        callAt(0x1B6DF0u); // SetRange256Mid(range)
    g.st32(sp + 8u, menu + 0x354u);
    g.st32(sp + 4u, menu + 0x274u);
    g.st32(sp, menu + 0x2D8u);
    setReg(ctx, 30, menu + 0x350u);
    for (uint32_t i = 4; i < 8; ++i)
    {
        const uint32_t owner = g.ld32(menu + 0x44u);
        setReg(ctx, 3, i * 4u);
        setReg(ctx, 2, owner + i * 4u);
        g.st32(owner + i * 4u + 0x1D0u, 0u);
    }
    setReg(ctx, 5, 8u);
    g.st32(g.ld32(menu + 0x44u) + 0xF4u, 0u);
    const uint32_t end = menu + 0x35Cu + 0x8Cu;
    setReg(ctx, 3, end);
    g.st32(sp + 0xCu, end);
    ctx->f[22] = 0.0f;
    g.st32(g.ld32(menu + 0x44u) + 0x2Cu, 0u);
    setReg(ctx, 20, 100u);
    ctx->f[21] = 1000.0f;
    g.st32(g.ld32(menu + 0x44u) + 0x1D0u, 0u);
    setReg(ctx, 2, g.ld32(menu + 0x44u));
    setReg(ctx, 4, menu + 0x2C4u);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x8Cu);
    callAt(0x3124F4u); // memset(+0x2C4, 0, 0x8C)
    const float fast = fbits(0x3F19999Au), slow = fbits(0x3E4CCCCDu); // 0.6, 0.2
    ctx->f[24] = fast;
    ctx->f[20] = 1.0f;
    ctx->f[23] = slow;
    setReg(ctx, 1, 0x3E4CCCCDu);
    setReg(ctx, 4, menu + 0x350u);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x8Cu);
    callAt(0x3124F4u); // memset(+0x350, 0, 0x8C)

    for (uint32_t w = menu + 0x350u; w + 0xCu < end; w += 0x1Cu)
    {
        g.stf(w + 4u, 0.0f);
        g.stf(w, 0.0f);
        setReg(ctx, 21, w + 0x1Cu + 4u);
        setReg(ctx, 22, w + 0x1Cu);
        setReg(ctx, 17, w + 0x10u);
        setReg(ctx, 18, w + 0x14u);
        setReg(ctx, 23, w + 8u);
        setReg(ctx, 19, w + 0xCu);
        const uint32_t r1 = divide(callAt(0x316030u), 100u); // rand() % 100
        setReg(ctx, 3, r1);
        ctx->f[0] = add_s(div_s(cvtsw(static_cast<int32_t>(r1)), ctx->f[21]), fast);
        g.stf(w + 0x10u, ctx->f[0]);
        const uint32_t r2 = divide(callAt(0x316030u), 100u);
        setReg(ctx, 3, r2);
        ctx->f[0] = add_s(div_s(cvtsw(static_cast<int32_t>(r2)), ctx->f[21]), slow);
        g.stf(w + 0x14u, ctx->f[0]);
        ctx->f[1] = div_s(1.0f, g.ldf(w + 0x10u));
        g.stf(w + 8u, ctx->f[1]);
        ctx->f[0] = div_s(1.0f, g.ldf(w + 0x14u));
        g.stf(w + 0xCu, ctx->f[0]);
        setReg(ctx, 3, end);
        setReg(ctx, 2, w + 0x1Cu + 0xCu < end ? 1u : 0u);
    }
    setReg(ctx, 17, menu + 0x3F4u);
    setReg(ctx, 18, menu + 0x3F8u);
    setReg(ctx, 19, end);
    setReg(ctx, 23, menu + 0x3ECu);

    g.st32(menu + 0x268u, 0u);
    g.st32(menu + 0x26Cu, 1u);
    setReg(ctx, 1, 0xC3080000u);
    ctx->f[0] = -136.0f;
    g.st32(menu + 0x290u, 0u);
    g.st32(menu + 0x270u, 0u);
    for (uint32_t i = 0; i < 5; ++i)
    {
        g.st32(menu + 0x274u + 4u * i, 0u);
        g.stf(menu + 0x2D8u + 0x1Cu * i, ctx->f[0]);
    }
    setReg(ctx, 4, 0xFFFFFFFFu);
    setReg(ctx, 3, menu + 0x2D8u + 0x1Cu * 5u);
    setReg(ctx, 2, 4u);
    g.st32(menu + 0x2A0u, 4u);

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    for (const auto &s : fsaves)
        ctx->f[s.reg] = g.ldf(frame.at(s.at));
    ret(ctx, 4u);
}
