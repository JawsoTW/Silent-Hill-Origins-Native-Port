// 0x27BB90 GeometryForAllLineIntersectionsMorphed(geometry, interpolator, line, context, callback, data): the line /
// triangle test of 0x279968 on the geometry's vertices blended between the interpolator's two morph targets as in
// 0x27C1E0 (the same target's vertices used in place, else each corner start + (end - start) * blend, built on the
// stack +0 / +0xC / +0x18). On the stack: d = end - start (+0x30), e1 (+0x70), e2 (+0x80), s (+0x90), p (+0xA0),
// q (+0xB0), the normal's edges (+0xC0 / +0xD0); det must be above the constant at gp-0x7FC0, low = -det * (the
// constant at gp-0x7FBC). The record (+0x40) gets the unit normal, v0 (+0xC), the triangle index (+0x18) and the
// vertex pointers (+0x1C / +0x20 / +0x24); callback(context, record, data) gets f12 = t / det and sees a3 = the
// callback. A callback returning 0 stops. Returns the triangle count when it is 0 or less, else 0.
// PS2RECOMP-QUIRK: sub.s / mul.s / add.s / neg.s / div.s / sqrt.s / c.lt.s / c.le.s as in the game (f0-f12, f20-f23).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x27BB90, GeometryForAllLineIntersectionsMorphed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x1B0);
    const uint32_t geometry = arg(ctx, 0), interpolator = arg(ctx, 1), line = arg(ctx, 2);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x140, 20}, {0x110, 23}, {0x100, 30}, {0x180, 16},
                                                             {0x170, 17}, {0x160, 18}, {0x150, 19}, {0x130, 21},
                                                             {0x120, 22}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0xF0, 31, false);
    for (int n = 23; n >= 20; --n)
        stf(stackFrame.at(0x190u + 8u * (n - 20)), ctx->f[n]);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0xF0, 31, false);
        for (int n = 23; n >= 20; --n)
            ctx->f[n] = ldf(stackFrame.at(0x190u + 8u * (n - 20)));
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9], &f10 = ctx->f[10], &f11 = ctx->f[11];
    float &f12 = ctx->f[12];
    setReg(ctx, 20, line);
    setReg(ctx, 23, geometry);
    setReg(ctx, 30, arg(ctx, 5));
    const uint32_t contextAt = stackFrame.at(0xE0), callbackAt = stackFrame.at(0xE4);
    g.st32(contextAt, arg(ctx, 3));
    g.st32(callbackAt, arg(ctx, 4));
    const uint32_t data = arg(ctx, 5);

    const uint32_t direction = stackFrame.at(0x30), record = stackFrame.at(0x40), edge1 = stackFrame.at(0x70);
    const uint32_t edge2 = stackFrame.at(0x80), fromV0 = stackFrame.at(0x90), p = stackFrame.at(0xA0);
    const uint32_t q = stackFrame.at(0xB0), normalEdge1 = stackFrame.at(0xC0), normalEdge2 = stackFrame.at(0xD0);
    f3 = ldf(line);
    f1 = sub_s(ldf(line + 0xCu), f3);
    f4 = ldf(line + 4u);
    f3 = ldf(line + 8u);
    f2 = sub_s(ldf(line + 0x10u), f4);
    stf(direction, f1);
    f0 = sub_s(ldf(line + 0x14u), f3);
    stf(direction + 4u, f2);
    stf(direction + 8u, f0);

    // the two morph targets' vertices and the blend
    const uint32_t targets = g.ld32(geometry + 0x5Cu);
    const uint32_t startAt = stackFrame.at(0x24), endAt = stackFrame.at(0x28), blendAt = stackFrame.at(0x2C);
    const int32_t startTarget = static_cast<int16_t>(g.ld16(interpolator + 4u));
    const int32_t endTarget = static_cast<int16_t>(g.ld16(interpolator + 6u));
    f1 = ldf(interpolator + 0x10u);
    f0 = mul_s(ldf(interpolator + 0xCu), f1);
    g.st32(startAt, g.ld32(targets + static_cast<uint32_t>(startTarget * 0x1C) + 0x14u));
    stf(blendAt, f0);
    g.st32(endAt, g.ld32(targets + static_cast<uint32_t>(endTarget * 0x1C) + 0x14u));
    uint32_t p0 = stackFrame.at(0), p1 = stackFrame.at(0xC), p2 = stackFrame.at(0x18);
    setReg(ctx, 16, p0);
    setReg(ctx, 18, p1);
    setReg(ctx, 17, p2);
    setReg(ctx, 22, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(geometry + 0x10u));
    if (count <= 0)
        return finish(static_cast<uint32_t>(count));
    uint32_t triangle = g.ld32(geometry + 0x2Cu);
    ctx->f[23] = ldf(reg(ctx, 28) - 0x7FC0u);
    ctx->f[22] = ldf(reg(ctx, 28) - 0x7FBCu);
    setReg(ctx, 21, 0xC);
    ctx->f[21] = 0.0f;
    ctx->f[20] = 1.0f;
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(geometry + 0x10u)); ++i, triangle += 8u)
    {
        setReg(ctx, 22, i);
        setReg(ctx, 19, triangle);
        const uint32_t start = g.ld32(startAt), end = g.ld32(endAt);
        if (start == end)
        {
            p0 = g.ld16(triangle) * 0xCu + end;
            p1 = g.ld16(triangle + 2u) * 0xCu + end;
            p2 = g.ld16(triangle + 4u) * 0xCu + end;
            setReg(ctx, 16, p0);
            setReg(ctx, 18, p1);
            setReg(ctx, 17, p2);
        }
        else
        {
            // blend each corner into p0 / p1 / p2 (the stack)
            auto blend = [&](uint32_t index, uint32_t out, bool first, float &x, float &y, float &z) {
                const uint32_t a = start + index * 0xCu, b = end + index * 0xCu;
                x = sub_s(ldf(b), ldf(a));
                stf(out, x);
                y = sub_s(ldf(b + 4u), ldf(a + 4u));
                stf(out + 4u, y);
                z = sub_s(ldf(b + 8u), ldf(a + 8u));
                if (first) // the blend stays in f4 for the other corners
                    f4 = ldf(blendAt);
                x = mul_s(x, f4);
                y = mul_s(y, f4);
                z = mul_s(z, f4);
                stf(out, x);
                stf(out + 4u, y);
                stf(out + 8u, z);
                x = add_s(x, f0 = ldf(a));
                stf(out, x);
                y = add_s(y, f0 = ldf(a + 4u));
                stf(out + 4u, y);
                z = add_s(z, f0 = ldf(a + 8u));
                stf(out + 8u, z);
            };
            blend(g.ld16(triangle), p0, true, f2, f1, f3);
            blend(g.ld16(triangle + 2u), p1, false, f3, f1, f2);
            blend(g.ld16(triangle + 4u), p2, false, f3, f1, f2);
        }
        f8 = sub_s(ldf(p1), f0 = ldf(p0));
        stf(edge1, f8);
        f10 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
        stf(edge1 + 4u, f10);
        f9 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
        stf(edge1 + 8u, f9);
        f4 = sub_s(ldf(p2), f0 = ldf(p0));
        stf(edge2, f4);
        f6 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
        stf(edge2 + 4u, f6);
        f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
        stf(edge2 + 8u, f1);
        // p = d x e2, det = e1 . p
        f5 = ldf(direction + 4u);
        f2 = ldf(direction + 8u);
        f7 = mul_s(f5, f4);
        f0 = ldf(direction);
        f5 = mul_s(f5, f1);
        f4 = mul_s(f2, f4);
        f3 = mul_s(f0, f6);
        f2 = mul_s(f2, f6);
        f0 = mul_s(f0, f1);
        f6 = sub_s(f3, f7);
        f5 = sub_s(f5, f2);
        f4 = sub_s(f4, f0);
        stf(p + 8u, f6);
        stf(p, f5);
        stf(p + 4u, f4);
        f8 = mul_s(f8, f5);
        f10 = mul_s(f10, f4);
        f9 = mul_s(f9, f6);
        f8 = add_s(f8, f10);
        f8 = add_s(f8, f9);
        if (!lt_s(ctx->f[23], f8))
            continue;
        f0 = neg_s(f8);
        f10 = mul_s(f0, ctx->f[22]); // low
        f11 = sub_s(f8, f10);        // high
        // u = s . p
        f2 = sub_s(ldf(line), f0 = ldf(p0));
        f3 = ldf(line + 4u);
        f1 = ldf(line + 8u);
        stf(fromV0, f2);
        f3 = sub_s(f3, f0 = ldf(p0 + 4u));
        stf(fromV0 + 4u, f3);
        f1 = sub_s(f1, f0 = ldf(p0 + 8u));
        stf(fromV0 + 8u, f1);
        f2 = mul_s(f2, f5);
        f3 = mul_s(f3, f4);
        f1 = mul_s(f1, f6);
        f2 = add_s(f2, f3);
        f9 = add_s(f2, f1);
        const bool uIn = le_s(f10, f9) && le_s(f9, f11);
        f3 = ldf(fromV0 + 8u);
        if (!uIn)
            continue;
        // q = s x e1, v = d . q
        f4 = ldf(edge1 + 4u);
        f2 = ldf(fromV0 + 4u);
        f7 = ldf(edge1 + 8u);
        f5 = mul_s(f3, f4);
        f0 = ldf(fromV0);
        f1 = ldf(edge1);
        f6 = mul_s(f2, f7);
        f4 = mul_s(f0, f4);
        f2 = mul_s(f2, f1);
        f3 = mul_s(f3, f1);
        f0 = mul_s(f0, f7);
        f6 = sub_s(f6, f5);
        f4 = sub_s(f4, f2);
        f3 = sub_s(f3, f0);
        stf(q, f6);
        stf(q + 8u, f4);
        stf(q + 4u, f3);
        f0 = ldf(direction);
        f2 = ldf(direction + 4u);
        f0 = mul_s(f0, f6);
        f1 = ldf(direction + 8u);
        f2 = mul_s(f2, f3);
        f1 = mul_s(f1, f4);
        f0 = add_s(f0, f2);
        f0 = add_s(f0, f1);
        bool vIn = false;
        if (le_s(f10, f0))
        {
            f0 = add_s(f9, f0);
            vIn = le_s(f0, f11);
        }
        f0 = ldf(q);
        if (!vIn)
            continue;
        // t = e2 . q
        f2 = ldf(edge2);
        f3 = ldf(edge2 + 4u);
        f4 = ldf(q + 4u);
        f2 = mul_s(f2, f0);
        f1 = ldf(edge2 + 8u);
        f3 = mul_s(f3, f4);
        f0 = ldf(q + 8u);
        f1 = mul_s(f1, f0);
        f2 = add_s(f2, f3);
        f2 = add_s(f2, f1);
        const bool low = le_s(f10, f2);
        f12 = f2;
        if (!(low && le_s(f2, f11)))
            continue;
        f12 = div_s(f12, f8);

        // the record
        for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
            g.st8(record + 0xCu + b, g.ld8(p0 + b));
        g.st32(record + 0x18u, i);
        g.st32(record + 0x1Cu, p0);
        g.st32(record + 0x20u, p1);
        g.st32(record + 0x24u, p2);
        f7 = sub_s(ldf(p1), f0 = ldf(p0));
        stf(normalEdge1, f7);
        f6 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
        stf(normalEdge1 + 4u, f6);
        f5 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
        stf(normalEdge1 + 8u, f5);
        f2 = sub_s(ldf(p2), f0 = ldf(p0));
        stf(normalEdge2, f2);
        f4 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
        stf(normalEdge2 + 4u, f4);
        f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
        stf(normalEdge2 + 8u, f1);
        f0 = mul_s(f6, f1);
        f6 = mul_s(f6, f2);
        f3 = mul_s(f7, f4);
        f2 = mul_s(f5, f2);
        f7 = mul_s(f7, f1);
        f5 = mul_s(f5, f4);
        f3 = sub_s(f3, f6);
        f2 = sub_s(f2, f7);
        f0 = sub_s(f0, f5);
        stf(record + 8u, f3);
        stf(record + 4u, f2);
        stf(record, f0);
        f0 = mul_s(f0, f0);
        f2 = mul_s(f2, f2);
        f3 = mul_s(f3, f3);
        f0 = add_s(f0, f2);
        f0 = add_s(f0, f3);
        f0 = sqrt_s(f0);
        f3 = f0;
        if (lt_s(ctx->f[21], f0))
            f3 = div_s(ctx->f[20], f0);
        f0 = mul_s(ldf(record), f3);
        f1 = mul_s(ldf(record + 4u), f3);
        f2 = mul_s(ldf(record + 8u), f3);
        stf(record, f0);
        stf(record + 4u, f1);
        stf(record + 8u, f2);
        setReg(ctx, 7, g.ld32(callbackAt));
        if (call(rdram, ctx, runtime, g.ld32(callbackAt), {g.ld32(contextAt), record, data}) == 0)
            return finish(0);
    }
    return finish(0);
}
