// 0x167668 UpdateDustEffect(effect, dt f12): the dust / smoke screen effect. The spawn rate (+0x50 per second
// since +0x4C on the clock [0x3386A4]) adds to +0x78; its whole part (at most 8, none when dt is 0) makes that many
// random specks this frame: quads of random size (+0x54) and angle at a random spot of the 448 x 512 screen, one of
// 16 texture rows, alpha from [0x3386A8]. The puff rate (+0x5C since +0x58) adds to +0x7C. Up to six puffs (0x24
// bytes from +0x80: alive, x, -, cell, alpha, size, -size... and two wobble angles) drift (+0x70 / +0x74) until
// they leave the top (128) and are drawn as wobbling full-height quads. Everything goes out in one indexed draw
// (the hook at [0x730FFC], texture +0x48, additive states). While +0x7C is above 1, one puff per unit is started in
// a free slot with random values. Leaves the registers, lo / hi and f0 as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include "decomp_d.h"

PS2X_DECOMP(0x167668, UpdateDustEffect, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    using ps2x_decomp_d::divuLo;
    const Guest g{rdram, ctx, runtime};
    const uint32_t effect = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xFC0);
    const uint32_t sp = frame.at(0);
    const auto saveArea = [&](int r) {
        return frame.at(r == 31 ? 0xEC0u : r == 30 ? 0xED0u : 0xF50u - static_cast<uint32_t>(r - 16) * 0x10u);
    };
    for (int r : {17, 19, 20, 21, 30, 16, 18, 22, 23})
        std::memcpy(mem(rdram, saveArea(r)), &ctx->r[r], 16);
    std::memcpy(mem(rdram, saveArea(31)), &ctx->r[31], 8);
    for (int k = 20; k <= 31; ++k)
        g.stf(frame.at(0xF60u + static_cast<uint32_t>(k - 20) * 8u), ctx->f[k]);
    const auto finish = [&]() {
        for (int r : {16, 17, 18, 19, 20, 21, 22, 23, 30})
            std::memcpy(&ctx->r[r], mem(rdram, saveArea(r)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, saveArea(31)), 8);
        for (int k = 20; k <= 31; ++k)
            ctx->f[k] = g.ldf(frame.at(0xF60u + static_cast<uint32_t>(k - 20) * 8u));
        retVoid(ctx);
    };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto random = [&]() { return callAt(0x281D28u); }; // RandomNext
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto ldf = [&](uint32_t off) { return g.ldf(effect + off); };
    const auto stf = [&](uint32_t off, float v) { g.stf(effect + off, v); };
    const auto intToFloat = [&](uint32_t at) { return cvtsw(static_cast<int32_t>(g.ld32(at))); };
    constexpr uint32_t kClock = 0x3386A4u, kAlphaScale = 0x3386A8u, kFullAlpha = 0x693FE0u;
    constexpr float kSpeckSize = 0.2f, kDepth = 5.0f;
    reload();

    // PS2RECOMP-QUIRK: add.s / sub.s / mul.s / div.s / cvt.w.s / cvt.s.w / c.lt.s / c.eq.s with host float rules
    float rate = mul_s(sub_s(g.ldf(kClock), ldf(0x4Cu)), ldf(0x50u));
    if (lt_s(rate, 0.0f))
        rate = 0.0f;
    const float pending = add_s(ldf(0x78u), rate);
    stf(0x78u, pending);
    float puffRate = mul_s(sub_s(g.ldf(kClock), ldf(0x58u)), ldf(0x5Cu));
    if (lt_s(puffRate, 0.0f))
        puffRate = 0.0f;
    int32_t specks = cvtws(pending);
    stf(0x7Cu, add_s(ldf(0x7Cu), mul_s(dt, puffRate)));
    stf(0x78u, sub_s(pending, cvtsw(specks)));
    if (!(specks < 9))
        specks = 8;
    if (eq_s(dt, 0.0f))
        specks = 0;
    a0 = sext(static_cast<uint32_t>(specks));
    const float aspect = g.ld32(g.ld32(0x33830Cu) + 0x198u) != 0 ? fbits(0x3F24924Au) : fbits(0x3F5B6DB7u);
    g.stf(sp + 0xEB0u, aspect);

    uint32_t vertex = sp, index = sp + 0xE00u, first = 0, quads = 0;
    const uint32_t alive = effect + 0x80u;
    // one vertex {x y z, -, u v, depth, -, r g b a} of the 0x40-byte layout
    const auto put = [&](float x, float y, float u, float v, float shade, float alpha) {
        g.stf(vertex + 8u, kSpeckSize);
        g.stf(vertex + 0x18u, kDepth);
        g.stf(vertex + 0x10u, u);
        g.stf(vertex + 0x14u, v);
        g.stf(vertex, x);
        g.stf(vertex + 4u, y);
        g.stf(vertex + 0x20u, shade);
        g.stf(vertex + 0x24u, shade);
        g.stf(vertex + 0x28u, shade);
        g.stf(vertex + 0x2Cu, alpha);
        vertex += 0x40u;
    };
    const auto triangles = [&](const uint32_t (&order)[6]) {
        for (uint32_t k = 0; k < 6; ++k)
            g.st16(index + k * 2u, static_cast<uint16_t>(first + order[k]));
        a0 = sext(first + (order[2] == 1 ? 2u : 3u));
        ++quads;
        first += 4u;
        index += 0xCu;
    };
    for (int32_t left = specks; left > 0; --left) // the specks
    {
        const uint32_t row = (random() & 0xFu) << 3;
        const float sx = cvtsw(static_cast<int32_t>(random() & 0x1FFu));
        const uint32_t r3 = random();
        divuLo(ctx, r3, 0x1C0u);
        const float sy = cvtsw(static_cast<int32_t>(static_cast<uint32_t>(ctx->hi)));
        const float size = mul_s(mul_s(div_s(cvtsw(static_cast<int32_t>(random() & 0xFFu)), 255.0f), ldf(0x54u)),
                                 fbits(0x3FD2D2D3u));
        const uint32_t r5 = random();
        const float wide = mul_s(size, g.ldf(sp + 0xEB0u));
        const float angle = mul_s(cvtsw(static_cast<int32_t>(r5 & 0xFFu)), fbits(0x3CC90FDBu));
        ctx->f[12] = angle;
        callAt(0x26C590u); // Sinf26C590
        const float s = ctx->f[0];
        ctx->f[12] = angle;
        callAt(0x26C3A0u); // Cosf26C3A0
        const float c = ctx->f[0];
        const uint32_t r6 = random();
        const float v0 = mul_s(cvtsw(static_cast<int32_t>(row)), 0.0625f), v1 = add_s(v0, 0.0625f);
        const float sw = mul_s(s, wide), ch = mul_s(c, size);
        const float shade = cvtsw(cvtws(mul_s(cvtsw(static_cast<int32_t>((r6 & 0x7Fu) + 0x40u)), g.ldf(kAlphaScale))));
        const float full = intToFloat(kFullAlpha);
        const float cw = mul_s(c, wide), sh = mul_s(s, size);
        put(add_s(sx, sw), add_s(sy, ch), 0.75f, v0, shade, 255.0f);
        put(add_s(sx, cw), sub_s(sy, sh), 1.0f, v0, shade, full);
        put(sub_s(sx, sw), sub_s(sy, ch), 1.0f, v1, shade, full);
        put(sub_s(sx, cw), add_s(sy, sh), 0.75f, v1, shade, full);
        triangles({0, 2, 1, 0, 3, 2});
    }

    // the puffs drift up
    int32_t drifting = 0;
    a1 = 0;
    a2 = sext(alive + 0xD8u);
    for (uint32_t k = 0; k < 6; ++k)
    {
        const uint32_t on = alive + k * 0x24u, p = effect + 0x84u + k * 0x24u;
        a0 = sext(on + 0x24u);
        if (g.ld32(on) == 0)
            continue;
        const float rise = mul_s(dt, ldf(0x70u));
        const float y = add_s(g.ldf(p + 0x14u), rise);
        const float x = add_s(g.ldf(p), mul_s(g.ldf(p + 4u), dt));
        g.stf(p + 0x14u, y);
        g.stf(p + 0x18u, add_s(g.ldf(p + 0x18u), mul_s(mul_s(dt, fbits(0x40D66666u)), ldf(0x74u))));
        g.stf(p, x);
        g.stf(p + 0x1Cu, add_s(g.ldf(p + 0x1Cu), mul_s(mul_s(dt, fbits(0x404AE148u)), ldf(0x74u))));
        if (lt_s(y, 128.0f))
            a1 = sext(static_cast<uint32_t>(++drifting));
        else
            g.st32(on, 0u);
    }
    setReg(ctx, 2, 0x24u);
    if (drifting > 0)
        for (uint32_t k = 0; k < 6; ++k)
        {
            const uint32_t off = mult(k, 0x24u);
            if (g.ld32(alive + off) == 0)
                continue;
            const uint32_t p = effect + off;
            const float u0 = mul_s(cvtsw(static_cast<int32_t>(g.ld32(p + 0x8Cu))), 0.25f);
            ctx->f[12] = g.ldf(p + 0x9Cu);
            callAt(0x26C590u);
            float wobble = ctx->f[0];
            const float u1 = add_s(u0, 0.25f);
            ctx->f[12] = g.ldf(p + 0xA0u);
            callAt(0x26C590u);
            wobble = mul_s(mul_s(wobble, ctx->f[0]), ldf(0x6Cu));
            const float half = mul_s(mul_s(ldf(0x68u), 0.5f), g.ldf(sp + 0xEB0u));
            const float centre = add_s(g.ldf(effect + 0x84u + off), wobble);
            const float top = g.ldf(p + 0x98u);
            const float v0 = mul_s(top, 0.0078125f), v1 = mul_s(add_s(top, g.ldf(p + 0x94u)), 0.0078125f);
            const int32_t a = static_cast<int32_t>(g.ld32(p + 0x90u));
            const float shade = cvtsw((a + static_cast<int32_t>(static_cast<uint32_t>(a) >> 31)) >> 1);
            const float full = intToFloat(kFullAlpha);
            const float leftX = sub_s(centre, half), rightX = add_s(centre, half);
            put(leftX, 0.0f, u0, v0, shade, full);
            put(rightX, 0.0f, u1, v0, shade, full);
            put(leftX, 448.0f, u0, v1, shade, full);
            put(rightX, 448.0f, 0.75f, v1, shade, full);
            g.st32(vertex - 0x100u + 4u, 0u);
            g.st32(vertex - 0xC0u + 4u, 0u);
            triangles({0, 1, 3, 0, 3, 2});
        }

    if (quads != 0) // draw it all
    {
        const auto state = [&](uint32_t which, uint64_t value) {
            a0 = which;
            a1 = value;
            callAt(g.ld32(0x730FE8u));
        };
        state(7u, 2u);
        state(14u, 0u);
        state(6u, 0u);
        state(8u, 0u);
        state(1u, sext(g.ld32(effect + 0x48u)));
        state(12u, 1u);
        state(20u, 2u);
        state(21u, 1u);
        state(10u, 5u);
        state(11u, 2u);
        a0 = 2;
        a1 = 0x42u;
        callAt(0x2312A8u); // SetRenderState2312A8
        state(20u, 1u);
        t0 = mult(quads, 6u);
        a0 = 3;
        a1 = sext(sp);
        a3 = sext(sp + 0xE00u);
        a2 = quads << 2;
        callAt(g.ld32(0x730FFCu)); // the indexed draw
        a0 = 2;
        a1 = 0x44u;
        callAt(0x2312A8u);
    }

    // new puffs, one per whole unit of +0x7C
    ctx->f[0] = ldf(0x7Cu);
    while (lt_s(1.0f, ctx->f[0]))
    {
        stf(0x7Cu, sub_s(ctx->f[0], 1.0f));
        int32_t slot = -1;
        a0 = 0;
        for (uint32_t k = 0; k < 6; ++k)
        {
            if (g.ld32(alive + k * 0x24u) == 0)
            {
                slot = static_cast<int32_t>(k);
                a0 = 7;
                break;
            }
            a0 = k + 1u;
        }
        const uint32_t off = mult(static_cast<uint32_t>(slot), 0x24u);
        if (slot == -1)
            setReg(ctx, 2, 0xFFFFFFFFu);
        else
        {
            g.st32(alive + off, 1u);
            a0 = random();
            a1 = sext(effect + 0x84u + off);
            g.stf(effect + 0x84u + off, cvtsw(static_cast<int32_t>(static_cast<uint32_t>(a0) & 0x1FFu)));
            const uint32_t r2 = random();
            divuLo(ctx, r2, 3u);
            a1 = ctx->hi;
            mult(static_cast<uint32_t>(slot), 0x24u);
            const uint32_t p = effect + off;
            g.st32(p + 0x8Cu, static_cast<uint32_t>(a1));
            a0 = sext(p);
            const float spread = ldf(0x64u);
            g.stf(p + 0x94u, spread);
            g.stf(p + 0x98u, sub_s(0.0f, spread));
            a0 = random();
            a1 = sext(effect + 0x9Cu + off);
            g.stf(effect + 0x9Cu + off, mul_s(cvtsw(static_cast<int32_t>(static_cast<uint32_t>(a0) & 0xFFu)), fbits(0x3CC90FDBu)));
            const uint32_t r4 = random();
            mult(static_cast<uint32_t>(slot), 0x24u);
            a1 = sext(r4);
            a0 = r4 & 0xFFu;
            a2 = sext(effect + 0xA0u + off);
            g.stf(effect + 0xA0u + off, mul_s(cvtsw(static_cast<int32_t>(r4 & 0xFFu)), fbits(0x3CC90FDBu)));
            const uint32_t r5 = random();
            mult(static_cast<uint32_t>(slot), 0x24u);
            a1 = sext(r5);
            a0 = r5 & 0xFFu;
            a2 = sext(effect + 0x88u + off);
            g.stf(effect + 0x88u + off,
                  mul_s(sub_s(mul_s(cvtsw(static_cast<int32_t>(r5 & 0xFFu)), fbits(0x3C008081u)), 1.0f), ldf(0x60u)));
            const uint32_t r6 = random();
            mult(static_cast<uint32_t>(slot), 0x24u);
            g.st32(effect + 0x90u + off, (r6 & 0x7Fu) + 0x40u);
            const uint32_t r7 = random();
            const uint32_t alpha = (r7 & 0x7Fu) + 0x40u;
            setReg(ctx, 2, alpha);
            g.st32(effect + 0x90u + off,
                   static_cast<uint32_t>(cvtws(mul_s(cvtsw(static_cast<int32_t>(alpha)), g.ldf(kAlphaScale)))));
        }
        ctx->f[0] = ldf(0x7Cu);
    }
    finish();
}
