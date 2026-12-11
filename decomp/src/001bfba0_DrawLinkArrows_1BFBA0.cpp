// 0x1BFBA0 DrawLinkArrows(menu, f12 scale): draws the arrows of a sprite menu toward the current entry's links. After
// sending +0x29C (Submit_1B4010), for each of the four links (+0xC..+0x18 of the 0x1C-byte entry +0x260 of 0x3394D8)
// that is not negative it sets the quad at +0x150 (SetSpriteQuad_1B38A8: colour +0x2A0, its alpha +0x2A3 0xFF when
// the link's flag +0x2B4.. is set, else 0x41; f12 / f13 the position, f14 / f15 the size +0x280 / +0x284 as ints,
// f16 [0x730FE0], f17 the scale, f18 / f19 +0x28C / +0x290, stack +0 / +8 +0x294 / +0x298) and sends it
// (CallHook730FF8_4 0x1B3FE0). Up: x (0x200 - w) / 2, y +0x288. Down: y 0x1C0 - h - +0x284, v flipped. Left / right:
// y (0x1C0 - w) / 2, x +0x288 or (0x200 - w) - +0x288, turned by -pi/2 / +pi/2 (RotateQuad_1B3490). Returns what the
// last call returned, or 0x1C0 when the last link is negative.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1BFBA0, DrawLinkArrows, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const uint32_t sp = frame.at(0);
    const int saves[4][2] = {{17, 0x30}, {18, 0x20}, {16, 0x40}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x50u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0x50u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto link = [&](uint32_t k) { // the current entry's link k (lo / hi from the index * 0x1C)
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(g.ld32(menu + 0x260u))) * 0x1C;
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return g.ld32(0x3394D8u + static_cast<uint32_t>(p) + 0xCu + 4u * k);
    };
    const auto asFloat = [&](uint32_t at) { return cvtsw(static_cast<int32_t>(g.ld32(at))); };
    const uint32_t quad = menu + 0x150u;
    const auto alpha = [&](uint32_t k) { g.st8(menu + 0x2A3u, g.ld32(menu + 0x2B4u + 4u * k) != 0 ? 0xFFu : 0x41u); };
    // the quad with f12 / f13 the position and stack +0 / +8 as given, then sent (turned first when angle != 0)
    const auto drawQuad = [&](float x, float y, float s0, float s8, uint32_t angleBits) {
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = asFloat(menu + 0x280u);
        ctx->f[15] = asFloat(menu + 0x284u);
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[17] = scale;
        ctx->f[18] = g.ldf(menu + 0x28Cu);
        ctx->f[19] = g.ldf(menu + 0x290u);
        g.stf(sp, s0);
        g.stf(sp + 8u, s8);
        args({quad, menu + 0x2A0u, 0u});
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8
        if (angleBits != 0)
        {
            ctx->f[12] = std::bit_cast<float>(angleBits);
            ctx->f[13] = 0.0f;
            ctx->f[14] = 0.0f;
            args({quad, 0u});
            callAt(0x1B3490u); // RotateQuad_1B3490
        }
        args({quad, 4u});
        return callAt(0x1B3FE0u); // CallHook730FF8_4
    };

    args({g.ld32(menu + 0x29Cu)});
    uint32_t v0 = callAt(0x1B4010u); // Submit_1B4010
    // PS2RECOMP-QUIRK: cvt.s.w / mul.s / add.s / neg.s with host float rules
    if (static_cast<int32_t>(link(0)) >= 0) // up
    {
        const uint32_t w = g.ld32(menu + 0x280u);
        const float x = mul_s(cvtsw(static_cast<int32_t>(0x200u - w)), 0.5f);
        alpha(0);
        v0 = drawQuad(x, asFloat(menu + 0x288u), g.ldf(menu + 0x294u), g.ldf(menu + 0x298u), 0u);
    }
    if (static_cast<int32_t>(link(1)) >= 0) // down
    {
        const uint32_t w = g.ld32(menu + 0x280u), h = g.ld32(menu + 0x288u), sh = g.ld32(menu + 0x284u);
        const float x = mul_s(cvtsw(static_cast<int32_t>(0x200u - w)), 0.5f);
        const float y = cvtsw(static_cast<int32_t>(0x1C0u - h - sh));
        alpha(1);
        const float v = g.ldf(menu + 0x298u);
        ctx->f[19] = add_s(g.ldf(menu + 0x290u), v);
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = cvtsw(static_cast<int32_t>(w));
        ctx->f[15] = cvtsw(static_cast<int32_t>(sh));
        ctx->f[16] = g.ldf(0x730FE0u);
        ctx->f[17] = scale;
        ctx->f[18] = g.ldf(menu + 0x28Cu);
        g.stf(sp, g.ldf(menu + 0x294u));
        g.stf(sp + 8u, neg_s(v));
        args({quad, menu + 0x2A0u, 0u});
        callAt(0x1B38A8u);
        args({quad, 4u});
        v0 = callAt(0x1B3FE0u);
    }
    if (static_cast<int32_t>(link(2)) >= 0) // left
    {
        const uint32_t w = g.ld32(menu + 0x280u);
        const float y = mul_s(cvtsw(static_cast<int32_t>(0x1C0u - w)), 0.5f);
        alpha(2);
        v0 = drawQuad(asFloat(menu + 0x288u), y, g.ldf(menu + 0x294u), g.ldf(menu + 0x298u), 0xBFC90FDBu);
    }
    if (static_cast<int32_t>(link(3)) < 0) // right
        return finish(0x1C0u);
    const uint32_t w = g.ld32(menu + 0x280u);
    const float y = mul_s(cvtsw(static_cast<int32_t>(0x1C0u - w)), 0.5f);
    const float right = cvtsw(static_cast<int32_t>(0x200u - w));
    alpha(3);
    v0 = drawQuad(sub_s(right, asFloat(menu + 0x288u)), y, g.ldf(menu + 0x294u), g.ldf(menu + 0x298u), 0x3FC90FDBu);
    return finish(v0);
}
