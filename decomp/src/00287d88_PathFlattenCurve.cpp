// 0x287D88 PathFlattenCurve(path, curve, depth): appends a cubic Bezier curve {p0 +0, c1 +8, c2 +0x10, p3 +0x18} to
// the 2D path (path[0]: growable array of 0x18-byte points, see 0x2879F8) as line segments. When depth runs out, or
// both control points lie close enough to the chord p0 -> p3 ((|c - p0|^2 - tolerance) * |chord|^2 below ((c - p0) .
// chord)^2, the tolerance at 0x706AB0), p3 is appended as a line point (type 1) with the unit direction from the
// previous point and the distance so far, the direction folded into the previous point's as in 0x2879F8 (or copied
// there for the path's second point). Otherwise the curve is split in two (0x287C68, halves on the stack at +0x40 /
// +0x60) and each half flattened with depth - 1. Returns what the game's v0 holds at the end (no defined result).
// PS2RECOMP-QUIRK: sub.s / mul.s / add.s / sqrt.s / div.s / c.lt.s as in the game (f0-f9).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x287D88, PathFlattenCurve, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xE0);
    const uint32_t path = arg(ctx, 0), curve = arg(ctx, 1);
    const uint32_t depth = arg(ctx, 2) - 1u;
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0xB0, 18}, {0xA0, 19}, {0x90, 20}, {0xD0, 16},
                                                             {0xC0, 17}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x80, 31, false);
    auto finish = [&](uint64_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x80, 31, false);
        setReg64(ctx, 2, value);
        retVoid(ctx);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9];
    setReg(ctx, 18, curve);
    setReg(ctx, 19, path);
    setReg(ctx, 20, depth);

    // append p3 as a line point (scratch: the step direction on the stack)
    auto lineTo = [&](uint32_t step) {
        const uint32_t points = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(path)});
        setReg(ctx, 16, points);
        const uint32_t point = call(rdram, ctx, runtime, 0x24A270u, {g.ld32(path), 0x30190u});
        const uint32_t previous = point - 0x18u;
        f0 = ldf(curve + 0x18u);
        f3 = ldf(previous + 8u);
        stf(point + 4u, f0);
        g.st32(point, 1);
        f0 = ldf(curve + 0x1Cu);
        stf(point + 8u, f0);
        f1 = sub_s(ldf(curve + 0x1Cu), f3);
        f2 = ldf(curve + 0x18u);
        stf(step, f1);
        f0 = sub_s(ldf(previous + 4u), f2);
        stf(step + 4u, f0);
        f1 = add_s(mul_s(f1, f1), mul_s(f0, f0));
        f4 = sqrt_s(f1);
        f0 = 0.0f;
        f3 = f4;
        if (lt_s(f0, f4))
        {
            f0 = 1.0f;
            f4 = div_s(f0, f4);
        }
        f2 = mul_s(ldf(step), f4);
        stf(point + 0xCu, f2);
        f0 = mul_s(ldf(step + 4u), f4);
        stf(point + 0x10u, f0);
        f1 = add_s(ldf(previous + 0x14u), f3);
        stf(point + 0x14u, f1);
        if (static_cast<int32_t>(points) < 2)
        {
            const uint32_t x = g.ld32(point + 0xCu), y = g.ld32(point + 0x10u); // ldl / ldr, sdl / sdr
            g.st32(previous + 0xCu, x);
            g.st32(previous + 0x10u, y);
            const uint64_t direction = static_cast<uint64_t>(y) << 32 | x;
            return finish(direction);
        }
        // the previous point's direction: the sum of both, scaled by 1 / (old direction . sum)
        f1 = add_s(ldf(previous + 0xCu), f2);
        stf(step, f1);
        f2 = add_s(ldf(previous + 0x10u), ldf(point + 0x10u));
        stf(step + 4u, f2);
        f4 = 1.0f;
        f3 = add_s(mul_s(ldf(previous + 0xCu), f1), mul_s(ldf(previous + 0x10u), f2));
        f4 = div_s(f4, f3);
        f1 = mul_s(f1, f4);
        stf(previous + 0xCu, f1);
        f0 = mul_s(ldf(step + 4u), f4);
        stf(previous + 0x10u, f0);
        return finish(sext(point - 0x8000u));
    };
    if (static_cast<int32_t>(depth) < 0)
        return lineTo(stackFrame.at(0));

    // is the curve flat: both control points near the chord?
    f0 = ldf(curve + 0x18u);
    f7 = ldf(curve);
    f1 = ldf(curve + 0x1Cu);
    f5 = ldf(curve + 4u);
    f4 = sub_s(f0, f7);
    f6 = sub_s(f1, f5);
    stf(stackFrame.at(0x10), f4);
    stf(stackFrame.at(0x14), f6);
    f2 = mul_s(f4, f4);
    f1 = mul_s(f6, f6);
    f9 = add_s(f2, f1);
    const uint32_t control = stackFrame.at(0x20);
    auto nearChord = [&](uint32_t c) {
        f0 = sub_s(ldf(c), f7);
        f1 = sub_s(ldf(c + 4u), f5);
        stf(control, f0);
        stf(control + 4u, f1);
        f3 = mul_s(f0, f4);
        f8 = ldf(0x706AB0u);
        f2 = mul_s(f1, f1);
        f0 = mul_s(f0, f0);
        f1 = mul_s(f1, f6);
        f0 = add_s(f0, f2);
        f1 = add_s(f3, f1);
        f0 = sub_s(f0, f8);
        f1 = mul_s(f1, f1);
        f0 = mul_s(f0, f9);
        return lt_s(f0, f1);
    };
    const uint32_t first = stackFrame.at(0x40), second = stackFrame.at(0x60);
    const bool flat = nearChord(curve + 8u) && nearChord(curve + 0x10u);
    setReg(ctx, 16, first);
    if (flat)
        return lineTo(stackFrame.at(0x30));

    // split and flatten both halves
    setReg(ctx, 17, second);
    call(rdram, ctx, runtime, 0x287C68u, {curve, first, second});
    call(rdram, ctx, runtime, 0x287D88u, {path, first, depth});
    call(rdram, ctx, runtime, 0x287D88u, {path, second, depth});
    return finish(reg64(ctx, 2));
}
