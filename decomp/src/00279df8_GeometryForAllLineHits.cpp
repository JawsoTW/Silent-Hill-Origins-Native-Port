// 0x279DF8 GeometryForAllLineHits(geometry, line, callback, data): for each of the geometry's triangles
// (geometry[0x10] of them, 8 bytes at geometry[0x2C]: three u16 vertex indices into the first morph target's
// 12-byte vertices, (geometry[0x5C])[0x14]) that 0x2917A8(line, v0, v1, v2) says the line hits, fills a record on
// the stack {normal +0 (the edges' cross product (v1 - v0) x (v2 - v0), normalised when its length is above 0),
// v0 +0xC, triangle index +0x18, the vertex pointers +0x1C / +0x20 / +0x24, the edges +0x30 / +0x40} and calls
// callback(line, record, data) with f12 = 0; a callback returning 0 stops. Returns the triangle count when it is 0
// or less, else 0.
// PS2RECOMP-QUIRK: the normal uses sub.s / mul.s / add.s / sqrt.s / div.s (f0-f7, f12, f20 = 1, f21 = 0 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x279DF8, GeometryForAllLineHits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x110); // the record at +0, callback / data at +0x50 / +0x54
    const uint32_t geometry = arg(ctx, 0), line = arg(ctx, 1);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    // the game's prologue saves (sq / sd / swc1 into its frame) and epilogue loads: callees can see them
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0xB0, 20}, {0x90, 22}, {0x80, 23}, {0xF0, 16}, {0xE0, 17},
                                                             {0xD0, 18}, {0xC0, 19}, {0xA0, 21}, {0x70, 30}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x60, 31, false);
    stf(stackFrame.at(0x108), ctx->f[21]);
    stf(stackFrame.at(0x100), ctx->f[20]);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x60, 31, false);
        ctx->f[21] = ldf(stackFrame.at(0x108));
        ctx->f[20] = ldf(stackFrame.at(0x100));
        return ret(ctx, value);
    };
    const uint32_t record = stackFrame.at(0);
    g.st32(stackFrame.at(0x50), arg(ctx, 2));
    g.st32(stackFrame.at(0x54), arg(ctx, 3));
    setReg(ctx, 20, 0);
    setReg(ctx, 22, geometry);
    setReg(ctx, 23, line);

    const uint32_t vertices = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u);
    setReg(ctx, 21, vertices);
    const int32_t count = static_cast<int32_t>(g.ld32(geometry + 0x10u));
    if (count <= 0)
        return finish(static_cast<uint32_t>(count));
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7];
    ctx->f[21] = 0.0f;
    ctx->f[20] = 1.0f;
    setReg(ctx, 30, 0xC);
    uint32_t triangle = g.ld32(geometry + 0x2Cu);
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(geometry + 0x10u)); ++i, triangle += 8u)
    {
        setReg(ctx, 20, i);
        setReg(ctx, 19, triangle);
        const uint32_t p0 = g.ld16(triangle) * 0xCu + vertices, p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
        const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices;
        setReg(ctx, 16, p0);
        setReg(ctx, 17, p1);
        setReg(ctx, 18, p2);
        if (call(rdram, ctx, runtime, 0x2917A8u, {line, p0, p1, p2}) == 0)
            continue;
        for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
            g.st8(record + 0xCu + b, g.ld8(p0 + b));
        g.st32(record + 0x18u, i);
        g.st32(record + 0x1Cu, p0);
        g.st32(record + 0x20u, p1);
        g.st32(record + 0x24u, p2);
        f7 = sub_s(ldf(p1), ldf(p0));
        stf(record + 0x30u, f7);
        f6 = sub_s(ldf(p1 + 4u), ldf(p0 + 4u));
        stf(record + 0x34u, f6);
        f5 = sub_s(ldf(p1 + 8u), ldf(p0 + 8u));
        stf(record + 0x38u, f5);
        f2 = sub_s(ldf(p2), ldf(p0));
        stf(record + 0x40u, f2);
        f4 = sub_s(ldf(p2 + 4u), ldf(p0 + 4u));
        stf(record + 0x44u, f4);
        f1 = sub_s(ldf(p2 + 8u), ldf(p0 + 8u));
        stf(record + 0x48u, f1);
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
        stf(record + 0u, f0);
        f0 = mul_s(f0, f0);
        f2 = mul_s(f2, f2);
        f3 = mul_s(f3, f3);
        f0 = add_s(f0, f2);
        f0 = add_s(f0, f3);
        f0 = sqrt_s(f0);
        f7 = f0;
        if (lt_s(ctx->f[21], f0))
            f7 = div_s(ctx->f[20], f0);
        f0 = ldf(record);
        f1 = ldf(record + 4u);
        f2 = ldf(record + 8u);
        f0 = mul_s(f0, f7);
        f1 = mul_s(f1, f7);
        f2 = mul_s(f2, f7);
        stf(record, f0);
        stf(record + 4u, f1);
        stf(record + 8u, f2);
        ctx->f[12] = 0.0f;
        if (call(rdram, ctx, runtime, g.ld32(stackFrame.at(0x50)), {line, record, g.ld32(stackFrame.at(0x54))}) == 0)
            return finish(0);
    }
    return finish(0);
}
