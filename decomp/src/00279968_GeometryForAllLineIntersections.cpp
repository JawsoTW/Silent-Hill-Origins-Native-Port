// 0x279968 GeometryForAllLineIntersections(geometry, line, context, callback, data): for each of the geometry's
// triangles (geometry[0x10] of them, 8 bytes at geometry[0x2C]: three u16 vertex indices into the first morph target's
// 12-byte vertices, (geometry[0x5C])[0x14]) that the line {start +0, end +0xC} crosses, calls callback(context, record,
// data) with f12 = the line parameter of the hit. The test is the usual edge / cross-product one, inline: direction d
// = end - start (+0 on the stack), edges e1 = v1 - v0 (+0x40) and e2 = v2 - v0 (+0x50), p = d x e2 (+0x70), det = e1 .
// p must be above the constant at gp-0x7FD8; with low = -det * (the constant at gp-0x7FD4) and high = det - low, s =
// start - v0 (+0x60) and q = s x e1 (+0x80): u = s . p in [low, high], v = d . q with v >= low and u + v <= high, t =
// e2 . q in [low, high]; f12 = t / det. The record (+0x10) gets the unit normal (e1 x e2 of the edges again, +0x90 /
// +0xA0, normalised when its length is above 0), v0 (+0xC), the triangle index (+0x18) and the vertex pointers (+0x1C /
// +0x20 / +0x24); the callback also sees a3 = v0's z bits. A callback returning 0 stops. Returns geometry[0x2C] when
// there are no triangles, else 0.
// PS2RECOMP-QUIRK: sub.s / mul.s / add.s / neg.s / div.s / sqrt.s / c.lt.s / c.le.s as in the game (f0-f12, f20-f23).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x279968, GeometryForAllLineIntersections, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x170);
    const uint32_t geometry = arg(ctx, 0), line = arg(ctx, 1), context = arg(ctx, 2), callback = arg(ctx, 3);
    const uint32_t data = arg(ctx, 4);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x140, 16}, {0x100, 20}, {0xE0, 22}, {0xD0, 23},
                                                             {0xC0, 30}, {0x130, 17}, {0x120, 18}, {0x110, 19},
                                                             {0xF0, 21}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0xB0, 31, false);
    for (int n = 23; n >= 20; --n)
        stf(stackFrame.at(0x150u + 8u * (n - 20)), ctx->f[n]);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0xB0, 31, false);
        for (int n = 23; n >= 20; --n)
            ctx->f[n] = ldf(stackFrame.at(0x150u + 8u * (n - 20)));
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9], &f10 = ctx->f[10], &f11 = ctx->f[11];
    float &f12 = ctx->f[12];
    setReg(ctx, 16, line);
    setReg(ctx, 20, geometry);
    setReg(ctx, 22, callback);
    setReg(ctx, 23, data);
    setReg(ctx, 30, context);

    const uint32_t direction = stackFrame.at(0), record = stackFrame.at(0x10), edge1 = stackFrame.at(0x40);
    const uint32_t edge2 = stackFrame.at(0x50), fromV0 = stackFrame.at(0x60), p = stackFrame.at(0x70);
    const uint32_t q = stackFrame.at(0x80), normalEdge1 = stackFrame.at(0x90), normalEdge2 = stackFrame.at(0xA0);
    f3 = ldf(line);
    f1 = sub_s(ldf(line + 0xCu), f3);
    f4 = ldf(line + 4u);
    f3 = ldf(line + 8u);
    f2 = sub_s(ldf(line + 0x10u), f4);
    stf(direction, f1);
    f0 = sub_s(ldf(line + 0x14u), f3);
    stf(direction + 4u, f2);
    stf(direction + 8u, f0);
    const uint32_t vertices = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u);
    setReg(ctx, 19, vertices);
    setReg(ctx, 18, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(geometry + 0x10u));
    uint32_t triangle = g.ld32(geometry + 0x2Cu);
    if (count <= 0)
        return finish(triangle);
    ctx->f[23] = ldf(reg(ctx, 28) - 0x7FD8u);
    ctx->f[22] = ldf(reg(ctx, 28) - 0x7FD4u);
    setReg(ctx, 21, 0xC);
    ctx->f[21] = 0.0f;
    ctx->f[20] = 1.0f;
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(geometry + 0x10u)); ++i, triangle += 8u)
    {
        setReg(ctx, 18, i);
        setReg(ctx, 17, triangle);
        const uint32_t p0 = g.ld16(triangle) * 0xCu + vertices, p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
        const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices;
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
        f4 = f0;
        if (lt_s(ctx->f[21], f0))
            f4 = div_s(ctx->f[20], f0);
        f0 = mul_s(ldf(record), f4);
        f1 = mul_s(ldf(record + 4u), f4);
        f2 = mul_s(ldf(record + 8u), f4);
        stf(record, f0);
        stf(record + 4u, f1);
        stf(record + 8u, f2);
        setReg(ctx, 7, g.ld32(p0 + 8u)); // lw a3 from the vertex copy
        if (call(rdram, ctx, runtime, callback, {context, record, data}) == 0)
            return finish(0);
    }
    return finish(0);
}
