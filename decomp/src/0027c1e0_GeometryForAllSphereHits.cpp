// 0x27C1E0 GeometryForAllSphereHits(geometry, interpolator, sphere, context, callback, data): for each of the geometry's
// triangles (geometry[0x10] of them, 8 bytes at geometry[0x2C]: three u16 vertex indices) that 0x290FA8(sphere, v0,
// v1, v2, record, &distance) says the sphere {centre +0, radius +0xC} touches, calls callback(context, record, data)
// with f12 = distance / radius (also stored back). The vertices come from the morph targets (0x1C bytes at
// geometry[0x5C], vertices at +0x14) named by the interpolator's start / end (s16 at +4 / +6): the same target's
// vertices are used in place, else each vertex is start + (end - start) * (interpolator[0xC] * interpolator[0x10]),
// built on the stack (+0 / +0xC / +0x18). The record (+0x30 on the stack) gets v0's position (+0xC), the triangle
// index (+0x18) and the vertex pointers (+0x1C / +0x20 / +0x24). A callback returning 0 stops. Returns the triangle
// count when it is 0 or less, else 0.
// PS2RECOMP-QUIRK: div.s / sub.s / mul.s / add.s as in the game (f0-f4, f12, f20 = 1 / radius).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x27C1E0, GeometryForAllSphereHits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x120);
    const uint32_t geometry = arg(ctx, 0), interpolator = arg(ctx, 1), sphere = arg(ctx, 2);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x90, 23}, {0x80, 30}, {0x100, 16}, {0xF0, 17},
                                                             {0xE0, 18}, {0xD0, 19}, {0xC0, 20}, {0xB0, 21},
                                                             {0xA0, 22}};
    saveRegister(0x90, 23, true);
    saveRegister(0x80, 30, true);
    stf(stackFrame.at(0x110), ctx->f[20]);
    for (const auto &r : kSaved)
        if (r.n != 23 && r.n != 30)
            saveRegister(r.offset, r.n, true);
    saveRegister(0x70, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x70, 31, false);
        ctx->f[20] = ldf(stackFrame.at(0x110));
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4];
    setReg(ctx, 23, geometry);
    setReg(ctx, 30, sphere);
    ctx->f[20] = div_s(1.0f, ldf(sphere + 0xCu));
    const uint32_t contextAt = stackFrame.at(0x64), callbackAt = stackFrame.at(0x68), dataAt = stackFrame.at(0x6C);
    g.st32(contextAt, arg(ctx, 3));
    g.st32(callbackAt, arg(ctx, 4));
    g.st32(dataAt, arg(ctx, 5));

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
    setReg(ctx, 19, p0);
    setReg(ctx, 22, p1);
    setReg(ctx, 21, p2);
    setReg(ctx, 20, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(geometry + 0x10u));
    if (count <= 0)
        return finish(static_cast<uint32_t>(count));
    uint32_t triangle = g.ld32(geometry + 0x2Cu);
    setReg(ctx, 17, triangle);
    setReg(ctx, 18, 0xC);
    const uint32_t record = stackFrame.at(0x30), distanceAt = stackFrame.at(0x60);
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(geometry + 0x10u)); ++i, triangle += 8u)
    {
        setReg(ctx, 20, i);
        setReg(ctx, 17, triangle);
        const uint32_t start = g.ld32(startAt), end = g.ld32(endAt);
        if (start == end)
        {
            p0 = g.ld16(triangle) * 0xCu + end;
            p1 = g.ld16(triangle + 2u) * 0xCu + end;
            p2 = g.ld16(triangle + 4u) * 0xCu + end;
            setReg(ctx, 19, p0);
            setReg(ctx, 22, p1);
            setReg(ctx, 21, p2);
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
        setReg(ctx, 16, record);
        if (call(rdram, ctx, runtime, 0x290FA8u, {sphere, p0, p1, p2, record, distanceAt}) == 0)
            continue;
        for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
            g.st8(record + 0xCu + b, g.ld8(p0 + b));
        f0 = mul_s(ldf(distanceAt), ctx->f[20]);
        g.st32(record + 0x18u, i);
        g.st32(record + 0x1Cu, p0);
        g.st32(record + 0x20u, p1);
        ctx->f[12] = f0;
        g.st32(record + 0x24u, p2);
        stf(distanceAt, f0);
        const uint32_t callback = g.ld32(callbackAt);
        setReg(ctx, 7, callback);
        if (call(rdram, ctx, runtime, callback, {g.ld32(contextAt), record, g.ld32(dataAt)}) == 0)
            return finish(0);
    }
    return finish(0);
}
