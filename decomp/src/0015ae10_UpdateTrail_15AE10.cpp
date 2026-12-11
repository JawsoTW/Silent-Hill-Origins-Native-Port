// 0x15AE10 UpdateTrail(trail, points, from, dt f12): adds the newest sample of a ribbon trail. The trail keeps a ring
// (+0x1C: records 0x14 bytes {points, alpha, time, tangents in, tangents out}, points +4, count +8, write +0xC,
// capacity +0x18) of +0x30 (a byte) points each, relative to the origin +0x98. A reset (+0x94) takes the origin from
// from+0x30 or the first point (Destroy24BCD0And2264B8 0x226760 on +0x24's +4); with from, the origin moves to
// from+0x30 and the move is kept (+0xA8) to be applied once more when +0xA4 is set (LinkIntoList731084 0x2264B8
// after each). A frozen trail (+0x34) only ticks its times (TickRingTimes 0x15CC18, rate dt * 10) and refits its
// bounds (FitBoundsToTrail 0x15C818). Otherwise the points (made relative) go in at the write slot with alpha from the
// animation (+0x28's +0xC, clamped to 0..1) and time newest + dt; +0x48 / +0x4C follow the animation's speed. The
// samples since the last update (+0x90 of them, parameters at +0x54 + 8 k, records at +0x50 + 8 k) are redone along
// the Hermite curve through the three newest records (tangents from the neighbours, lengths as Vec3Length 0x24EAA0
// gives them for the first difference twice, as the game does). When the newest moved more than +0x4C, up to 8 new
// samples (SoftFloatToUInt 0x1F8088 of distance / +0x4C + 1) go in along the curve (PushRingSample 0x15CCE8) with
// tangents square to the newest step; else the newest goes in as it is. Then the bounds are refitted and the
// animation (+0x28: {anim, time, interpolator}) moves on by dt, at most to its end (AnimInterpolatorAddTime 0x275930,
// CallTargetHook_15CAE0). Leaves the registers the callees see, f12 and lo / hi as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x15AE10, UpdateTrail, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t trail = arg(ctx, 0), points = arg(ctx, 1), from = arg(ctx, 2);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x200);
    const uint32_t sp = frame.at(0);
    const int saves[9][2] = {{16, 0x1D0}, {17, 0x1C0}, {20, 0x190}, {18, 0x1B0}, {19, 0x1A0},
                             {21, 0x180}, {22, 0x170}, {23, 0x160}, {31, 0x150}};
    const int fsaves[3][2] = {{22, 0x1F0}, {21, 0x1E8}, {20, 0x1E0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    for (const auto &fv : fsaves)
        g.stf(frame.at(static_cast<uint32_t>(fv[1])), ctx->f[fv[0]]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        for (const auto &fv : fsaves)
            ctx->f[fv[0]] = g.ldf(frame.at(static_cast<uint32_t>(fv[1])));
        ret(ctx, v0);
    };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto S = [](uint32_t v) { return sext(v); };
    const auto lt = [](uint32_t x, uint32_t y) { return static_cast<int32_t>(x) < static_cast<int32_t>(y); };
    const auto ld64 = [&](uint32_t at) { return static_cast<uint64_t>(g.ld32(at)) | static_cast<uint64_t>(g.ld32(at + 4u)) << 32; };
    const auto copy12 = [&](uint32_t to, uint32_t fromAt) {
        const uint64_t lo8 = ld64(fromAt);
        const uint32_t w = g.ld32(fromAt + 8u);
        g.st32(to, static_cast<uint32_t>(lo8));
        g.st32(to + 4u, static_cast<uint32_t>(lo8 >> 32));
        g.st32(to + 8u, w);
        return std::pair<uint64_t, uint32_t>{lo8, w};
    };
    constexpr uint32_t kDestroy = 0x226760u, kLink = 0x2264B8u, kFit = 0x15C818u, kPush = 0x15CCE8u;
    constexpr uint32_t kNormalize = 0x24EA20u, kLength = 0x24EAA0u;
    const uint32_t origin = trail + 0x98u, ring = g.ld32(trail + 0x1Cu);
    (void)ring;
    reload();

    // PS2RECOMP-QUIRK: add.s / sub.s / mul.s / div.s / sqrt.s / cvt.s.w / c.lt.s / c.eq.s with host float rules
    // the origin
    if (g.ld32(trail + 0x94u) != 0) // a reset
    {
        if (points == 0)
        {
            g.st32(trail + 0x38u, 1u);
            return finish(1u);
        }
        a1 = S(origin);
        g.st32(trail + 0x94u, 0u);
        if (from != 0)
            copy12(origin, from + 0x30u);
        else
        {
            const auto [lo8, w] = copy12(origin, points);
            t0 = lo8;
            t1 = S(w);
        }
        a2 = 0;
        a0 = S(g.ld32(g.ld32(trail + 0x24u) + 4u));
        callAt(kDestroy);
    }
    a2 = 0;
    const auto moveOrigin = [&]() {
        const uint32_t node = g.ld32(g.ld32(trail + 0x24u) + 4u);
        a1 = S(origin);
        a0 = S(node);
        callAt(kDestroy);
        a0 = S(node);
        callAt(kLink);
    };
    if (from != 0) // follow from+0x30, keeping the move
    {
        const float ox = g.ldf(origin), oy = g.ldf(origin + 4u), oz = g.ldf(origin + 8u);
        const float dx = sub_s(g.ldf(from + 0x30u), ox);
        g.stf(trail + 0xA8u, dx);
        const float dy = sub_s(g.ldf(from + 0x34u), oy);
        g.stf(trail + 0xACu, dy);
        const float dz = sub_s(g.ldf(from + 0x38u), oz);
        g.stf(trail + 0xB0u, dz);
        g.stf(origin, add_s(ox, dx));
        g.stf(origin + 4u, add_s(oy, dy));
        g.stf(origin + 8u, add_s(oz, dz));
        moveOrigin();
    }
    a2 = 0;
    if (g.ld32(trail + 0xA4u) != 0) // the kept move once more
    {
        g.st32(trail + 0xA4u, 0u);
        for (uint32_t k = 0; k < 12u; k += 4u)
            g.stf(origin + k, add_s(g.ldf(origin + k), g.ldf(trail + 0xA8u + k)));
        moveOrigin();
    }
    a0 = S(trail);
    if (g.ld32(trail + 0x34u) != 0) // frozen: only the times
    {
        g.stf(trail + 0x44u, mul_s(dt, 10.0f));
        callAt(0x15CC18u); // TickRingTimes
        a0 = S(trail);
        return finish(callAt(kFit));
    }

    // the points, relative to the origin
    a0 = 0;
    if (g.ld8(trail + 0x30u) != 0)
        for (uint32_t i = 0, p = points; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld8(trail + 0x30u)); p += 0xCu)
        {
            const float px = g.ldf(p), py = g.ldf(p + 4u), pz = g.ldf(p + 8u);
            g.stf(p, sub_s(px, g.ldf(origin)));
            g.stf(p + 4u, sub_s(py, g.ldf(origin + 4u)));
            g.stf(p + 8u, sub_s(pz, g.ldf(origin + 8u)));
            a0 = ++i;
        }
    // alpha and the step length from the animation
    float alpha = 1.0f, newestTime = 0.0f;
    const uint32_t anim = g.ld32(trail + 0x28u);
    if (anim != 0)
    {
        const float speed = g.ldf(anim + 0x10u);
        if (lt_s(2.0f, speed))
        {
            g.stf(trail + 0x48u, speed);
            g.stf(trail + 0x4Cu, mul_s(add_s(mul_s(sub_s(speed, 2.0f), 19.0f), 16.0f), fbits(0x3C000000u)));
        }
        else
        {
            const float half = mul_s(speed, 0.5f);
            g.stf(trail + 0x48u, half);
            if (lt_s(half, fbits(0x3D4CCCCDu)))
                g.stf(trail + 0x48u, fbits(0x3D4CCCCDu));
            else if (lt_s(1.0f, half))
                g.stf(trail + 0x48u, 1.0f);
        }
        alpha = g.ldf(g.ld32(trail + 0x28u) + 0xCu);
    }
    uint32_t rg = g.ld32(trail + 0x1Cu);
    a0 = S(rg);
    // the n-th newest record of the ring (raw index, before the count check)
    const auto rawIndex = [&](uint32_t n, uint32_t count, uint32_t write, uint32_t cap) {
        const uint32_t i = lt(n, count) ? n : count - 1u;
        return lt(write, i + 1u) ? (write - 1u) - (i - cap) : (write - 1u) - i;
    };
    if (static_cast<int32_t>(g.ld32(rg + 8u)) > 0) // the newest record's time
    {
        uint32_t at = rawIndex(0u, g.ld32(rg + 8u), g.ld32(rg + 0xCu), g.ld32(rg + 0x18u));
        if (!lt(at, g.ld32(rg + 8u)))
            at = 0;
        a1 = S(at);
        const uint32_t rec = g.ld32(rg) + mult(at, 0x14u);
        a0 = S(rec);
        for (uint32_t k = 0; k < 0x14u; k += 4u)
            g.st32(sp + k, g.ld32(rec + k));
        newestTime = add_s(g.ldf(sp + 8u), dt);
    }
    // the points go in at the write slot
    rg = g.ld32(trail + 0x1Cu);
    a2 = S(rg);
    a1 = 0x14u;
    a3 = 0;
    const uint32_t slot = g.ld32(rg) + mult(g.ld32(rg + 0xCu), 0x14u);
    a0 = S(slot);
    if (static_cast<int32_t>(g.ld32(rg + 4u)) > 0)
    {
        uint32_t src = points;
        for (uint32_t off = 0; static_cast<int32_t>(static_cast<uint32_t>(a3)) < static_cast<int32_t>(g.ld32(rg + 4u)); off += 0xCu, src += 0xCu)
        {
            const uint32_t to = g.ld32(slot) + off;
            a3 = a3 + 1u;
            const auto [lo8, w] = copy12(to, src);
            t0 = lo8;
            t1 = S(w);
            a1 = S(src + 0xCu);
        }
    }
    float clamped = alpha;
    if (lt_s(alpha, 0.0f))
        clamped = 0.0f;
    else if (lt_s(1.0f, alpha))
        clamped = 1.0f;
    g.stf(slot + 8u, newestTime);
    g.stf(slot + 4u, clamped);
    {
        const uint32_t count = g.ld32(rg + 8u);
        a0 = S(count);
        g.st32(rg + 0xCu, g.ld32(rg + 0xCu) + 1u);
        if (lt(count, g.ld32(rg + 0x18u)))
            g.st32(rg + 8u, count + 1u);
        if (g.ld32(rg + 0xCu) == g.ld32(rg + 0x18u))
            g.st32(rg + 0xCu, 0u);
    }

    // the four newest records
    rg = g.ld32(trail + 0x1Cu);
    a2 = S(rg);
    t0 = S(rg);
    uint32_t recs[4];
    {
        const uint32_t base = g.ld32(rg);
        uint32_t raw = rawIndex(0u, g.ld32(rg + 8u), g.ld32(rg + 0xCu), g.ld32(rg + 0x18u));
        for (uint32_t n = 0; n < 4u; ++n)
        {
            const uint32_t count = g.ld32(rg + 8u);
            if (!lt(raw, count))
                raw = 0;
            recs[n] = g.ld32(rg) + mult(raw, 0x14u);
            if (n < 3u)
            {
                a3 = S(raw);
                a1 = S(n == 0 ? raw * 0x14u : count - 1u);
                a0 = S(n == 0 ? count - 1u : raw * 0x14u);
                t1 = S(lt(n + 1u, count) ? n + 1u : count - 1u);
                raw = rawIndex(n + 1u, count, g.ld32(rg + 0xCu), g.ld32(rg + 0x18u));
            }
            else
            {
                a1 = S(raw);
                a3 = 0;
                a0 = S(base);
            }
            a2 = S(base);
        }
    }
    const uint32_t r0 = recs[0], r1 = recs[1], r2 = recs[2], r3 = recs[3]; // s3 s1 s2 s5
    const auto pt = [&](uint32_t rec, uint32_t off) { return g.ld32(rec) + off; };
    const uint32_t n = g.ld8(trail + 0x30u);
    t0 = n;
    // how far the newest moved
    ctx->f[12] = -1.0f;
    if (n != 0)
    {
        a2 = n;
        a1 = 0xCu;
        a0 = mult(0u, 0xCu);
        for (uint32_t i = 0; i < n;)
        {
            const uint32_t off = static_cast<uint32_t>(a0);
            const float dx = sub_s(g.ldf(pt(r0, off)), g.ldf(pt(r1, off)));
            g.stf(sp, dx);
            const float dy = sub_s(g.ldf(pt(r0, off) + 4u), g.ldf(pt(r1, off) + 4u));
            g.stf(sp + 4u, dy);
            const float dz = sub_s(g.ldf(pt(r0, off) + 8u), g.ldf(pt(r1, off) + 8u));
            g.stf(sp + 8u, dz);
            const float d = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
            if (lt_s(ctx->f[12], d))
                ctx->f[12] = d;
            i = (i + 1u) & 0xFFu;
            a3 = i;
            a0 = mult(i, 0xCu);
        }
    }
    float moved = sqrt_s(ctx->f[12]); // f21
    if (!eq_s(moved, moved))
    {
        callAt(0x26D4B8u); // Sqrtf26D4B8
        moved = ctx->f[0];
    }

    const auto vsub = [&](uint32_t to, uint32_t ra, uint32_t rb, uint32_t off) { // to = point a - point b
        for (uint32_t k = 0; k < 12u; k += 4u)
            g.stf(to + k, sub_s(g.ldf(pt(ra, off) + k), g.ldf(pt(rb, off) + k)));
    };
    const auto normalize = [&](uint32_t v) { a0 = S(v); a1 = a0; callAt(kNormalize); };
    const auto length = [&](uint32_t v) { a0 = S(v); callAt(kLength); return ctx->f[0]; };
    // tangents of record at: direction norm(a - b), times the length of (c - d) as the game takes it twice
    // (the vector at sp+0xD0 / sp+0x100 is worked out but not used)
    const auto tangents = [&](uint32_t at, uint32_t ra, uint32_t rb, uint32_t rc, uint32_t rd, uint32_t rf,
                              uint32_t dirAt, uint32_t lenAt, uint32_t countAt) {
        if (!(static_cast<int32_t>(g.ld32(countAt)) > 0))
            return;
        for (uint32_t i = 0, off = 0; i == 0 || lt(i, g.ld32(countAt)); ++i, off += 0xCu)
        {
            vsub(dirAt, ra, rb, off);
            normalize(dirAt);
            vsub(lenAt, ra, rc, off);
            vsub(lenAt + 0x10u, rd, rf, off);
            const float l0 = length(lenAt);
            const float l1 = length(lenAt);
            for (uint32_t k = 0; k < 12u; k += 4u)
                g.stf(g.ld32(at + 0xCu) + off + k, mul_s(g.ldf(dirAt + k), l0));
            for (uint32_t k = 0; k < 12u; k += 4u)
                g.stf(g.ld32(at + 0x10u) + off + k, mul_s(g.ldf(dirAt + k), l1));
        }
    };
    // Hermite weights h00 h01 h10 h11 for t, in the game's order
    struct Weights { float h00, h01, h10, h11; };
    const auto weights = [](float t) {
        const float t2 = mul_s(t, t), t3 = mul_s(t2, t), t2x3 = mul_s(t2, 3.0f);
        Weights w;
        w.h10 = add_s(sub_s(t3, add_s(t2, t2)), t);
        w.h00 = add_s(sub_s(add_s(t3, t3), t2x3), 1.0f);
        w.h01 = add_s(mul_s(t3, -2.0f), t2x3);
        w.h11 = sub_s(t3, t2);
        return w;
    };
    // out[i] = pa * h00 + pb * h01 + tc * h10 + td * h11 for the points of the records at the stack words
    // aAt / bAt and the tangents +0xC of the one at cAt and +0x10 of the one at dAt; out from the word at outAt,
    // the weights from wAt
    const auto curve = [&](uint32_t outAt, uint32_t aAt, uint32_t bAt, uint32_t cAt, uint32_t dAt, uint32_t wAt,
                           uint32_t countAt) {
        a2 = 0;
        if (!(static_cast<int32_t>(g.ld32(countAt)) > 0))
            return;
        a1 = 0;
        do
        {
            const uint32_t off = static_cast<uint32_t>(a1);
            const uint32_t out = g.ld32(outAt) + off;
            a0 = S(out);
            float acc[3];
            for (uint32_t k = 0; k < 3u; ++k)
            {
                acc[k] = mul_s(g.ldf(g.ld32(g.ld32(aAt)) + off + 4u * k), g.ldf(wAt));
                g.stf(out + 4u * k, acc[k]);
            }
            const uint32_t terms[3][3] = {{bAt, 0x0u, 4u}, {cAt, 0xCu, 8u}, {dAt, 0x10u, 0xCu}};
            for (const auto &tm : terms)
                for (uint32_t k = 0; k < 3u; ++k)
                {
                    acc[k] = add_s(acc[k], mul_s(g.ldf(g.ld32(g.ld32(tm[0]) + tm[1]) + off + 4u * k), g.ldf(wAt + tm[2])));
                    g.stf(out + 4u * k, acc[k]);
                }
            a2 = a2 + 1u;
            a1 = off + 0xCu;
        } while (lt(static_cast<uint32_t>(a2), g.ld32(countAt)));
    };
    const auto lerp = [](float a, float b, float t) { return add_s(mul_s(sub_s(a, b), t), b); }; // b + (a - b) t

    if (g.ld32(trail + 0x90u) != 0) // redo the samples since the last update along the new curve
    {
        g.st32(sp + 0x94u, sp + 0x34u);
        g.st32(sp + 0x30u, g.ld8(trail + 0x30u));
        g.st32(sp + 0x20u, r0);
        g.st32(sp + 0x24u, r1);
        g.st32(sp + 0x28u, r2);
        g.st32(sp + 0x2Cu, r3);
        tangents(r2, r1, r3, r2, r3, r2, sp + 0xB0u, sp + 0xC0u, sp + 0x30u);
        tangents(r1, r0, r2, r1, r2, r1, sp + 0xB0u, sp + 0xC0u, sp + 0x30u);
        if (g.ld32(trail + 0x90u) != 0)
        {
            t1 = S(sp + 0x94u);
            for (uint32_t k = 0;;)
            {
                a3 = k * 8u;
                const float t = g.ldf(trail + 0x54u + k * 8u);
                t0 = k + 1u;
                a2 = 0;
                const Weights w = weights(t);
                g.stf(sp + 4u, w.h01);
                g.stf(sp + 0xCu, w.h11);
                g.stf(sp, w.h00);
                g.stf(sp + 8u, w.h10);
                curve(sp + 0x94u, sp + 0x28u, sp + 0x24u, sp + 0x28u, sp + 0x24u, sp, sp + 0x30u);
                const uint32_t ra = g.ld32(sp + 0x24u), rb = g.ld32(sp + 0x28u);
                a2 = 0;
                a0 = g.ld8(trail + 0x30u);
                g.stf(sp + 0x98u, lerp(g.ldf(ra + 4u), g.ldf(rb + 4u), t));
                g.stf(sp + 0x9Cu, lerp(g.ldf(ra + 8u), g.ldf(rb + 8u), t));
                if (a0 != 0)
                {
                    a3 = S(trail + 0x50u + k * 8u);
                    a1 = 0;
                    do
                    {
                        const uint32_t off = static_cast<uint32_t>(a1);
                        const uint32_t rec = g.ld32(static_cast<uint32_t>(a3));
                        a2 = a2 + 1u;
                        const uint32_t src = g.ld32(sp + 0x94u) + off;
                        const auto [lo8, wd] = copy12(g.ld32(rec) + off, src);
                        (void)lo8;
                        a0 = S(wd);
                        a1 = off + 0xCu;
                    } while (static_cast<uint32_t>(a2) < g.ld8(trail + 0x30u));
                }
                k = static_cast<uint32_t>(t0);
                if (!(k < g.ld32(trail + 0x90u)))
                    break;
            }
        }
    }

    a1 = S(r0);
    // PS2RECOMP-QUIRK: div.s by zero when the step +0x4C or the sample count is 0
    if (lt_s(moved, g.ldf(trail + 0x4Cu)) || lt(g.ld32(g.ld32(trail + 0x1Cu) + 8u), 2u))
    {
        a0 = S(trail);
        callAt(kPush);
        g.st32(trail + 0x90u, 0u);
    }
    else
    {
        ctx->f[12] = add_s(div_s(moved, g.ldf(trail + 0x4Cu)), 1.0f);
        callAt(0x1F8088u); // SoftFloatToUInt
        uint64_t steps = reg64(ctx, 2); // s7
        a1 = g.ld8(trail + 0x30u);
        a0 = steps < 9u ? 1u : 0u;
        if (a0 == 0)
            steps = 8u;
        const uint32_t s7 = static_cast<uint32_t>(steps);
        // the stack record: {s3, s1, s2, s2, n}, points at sp+0x14, alpha +0x78, time +0x7C (head at sp+0x74)
        g.st32(sp + 0x74u, sp + 0x14u);
        g.st32(sp, r0);
        g.st32(sp + 4u, r1);
        g.st32(sp + 8u, r2);
        g.st32(sp + 0xCu, r2);
        g.st32(sp + 0x10u, static_cast<uint32_t>(a1));
        if (a1 != 0)
            tangents(r1, r0, r2, r1, r2, r1, sp + 0xE0u, sp + 0xF0u, sp + 0x10u);
        // the newest record's own line: its first point minus its last
        a0 = 0xCu;
        for (uint32_t k = 0; k < 12u; k += 4u)
        {
            const uint32_t last = mult(g.ld32(sp + 0x10u), 0xCu) + g.ld32(r0);
            g.stf(sp + 0x110u + k, sub_s(g.ldf(g.ld32(r0) + k), g.ldf(last - 0xCu + k)));
        }
        normalize(sp + 0x110u);
        // the newest tangents: square to that line in the plane of the last step, as long as the step
        for (uint32_t i = 0, off = 0; lt(i, g.ld32(sp + 0x10u)); ++i, off += 0xCu)
        {
            vsub(sp + 0x120u, r0, r1, off);
            const float len = length(sp + 0x120u);
            const float cx = g.ldf(sp + 0x120u), cy = g.ldf(sp + 0x124u), cz = g.ldf(sp + 0x128u);
            const float dx = g.ldf(sp + 0x110u), dy = g.ldf(sp + 0x114u), dz = g.ldf(sp + 0x118u);
            const float ex = sub_s(mul_s(cy, dz), mul_s(cz, dy));
            const float ez = sub_s(mul_s(cx, dy), mul_s(cy, dx));
            const float ey = sub_s(mul_s(cz, dx), mul_s(cx, dz));
            g.stf(sp + 0x130u, ex);
            g.stf(sp + 0x138u, ez);
            g.stf(sp + 0x134u, ey);
            g.stf(sp + 0x148u, sub_s(mul_s(dx, ey), mul_s(dy, ex)));
            g.stf(sp + 0x144u, sub_s(mul_s(dz, ex), mul_s(dx, ez)));
            g.stf(sp + 0x140u, sub_s(mul_s(dy, ez), mul_s(dz, ey)));
            normalize(sp + 0x140u);
            copy12(g.ld32(r0 + 0x10u) + off, sp + 0x140u);
            for (uint32_t k = 0; k < 12u; k += 4u)
                g.stf(g.ld32(r0 + 0xCu) + off + k, mul_s(g.ldf(sp + 0x140u + k), len));
        }
        // PS2RECOMP-QUIRK: div.s 1 / 0 when SoftFloatToUInt answers 0
        const float step = div_s(1.0f, cvtsw(static_cast<int32_t>(s7)));
        a0 = 0;
        float t = step;
        for (uint32_t j = 0; s7 != 0;)
        {
            g.stf(trail + 0x54u + j * 8u, t);
            const Weights w = weights(t);
            a2 = 0;
            g.stf(sp + 0x94u, w.h01);
            g.stf(sp + 0x9Cu, w.h11);
            const float next = add_s(t, step);
            g.stf(sp + 0x90u, w.h00);
            g.stf(sp + 0x98u, w.h10);
            curve(sp + 0x74u, sp + 4u, sp, sp, sp + 4u, sp + 0x90u, sp + 0x10u);
            const uint32_t ra = g.ld32(sp), rb = g.ld32(sp + 4u);
            a0 = S(trail);
            a1 = S(sp + 0x74u);
            g.stf(sp + 0x78u, lerp(g.ldf(ra + 4u), g.ldf(rb + 4u), t));
            g.stf(sp + 0x7Cu, lerp(g.ldf(ra + 8u), g.ldf(rb + 8u), t));
            const uint32_t rec = callAt(kPush);
            a0 = ++j;
            g.st32(trail + 0x50u + (j - 1u) * 8u, rec);
            t = next;
            if (!(j < s7))
                break;
        }
        g.st32(trail + 0x90u, s7);
    }
    a0 = S(trail);
    uint32_t v0 = callAt(kFit);

    // the animation moves on by dt, at most to its end
    const uint32_t an = g.ld32(trail + 0x28u);
    if (an != 0)
    {
        float by = dt;
        const float now = g.ldf(an + 4u), end = g.ldf(g.ld32(an) + 0xCu);
        if (lt_s(end, add_s(by, now)))
            by = sub_s(end, now);
        a0 = S(g.ld32(an + 8u));
        ctx->f[12] = by;
        callAt(0x275930u); // AnimInterpolatorAddTime
        g.stf(an + 4u, add_s(g.ldf(an + 4u), by));
        a0 = S(an);
        v0 = callAt(0x15CAE0u); // CallTargetHook_15CAE0
    }
    return finish(v0);
}
