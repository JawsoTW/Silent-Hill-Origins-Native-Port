// 0x2879F8 PathClose(path): closes a 2D path. path[0x18] holds the segment list (+0: a growable array {data +0,
// count +4, capacity +8, element size +0xC} of 0x18-byte points {type +0, x +4, y +8, direction x / y +0xC / +0x10,
// distance along the path +0x14}) and a closed flag (+8). When the last point is not on the first one, appends a point
// (type 1) at the first point's position with the unit direction from the previous point and the distance so far, and
// folds that direction into the previous point's (when the path had 2 or more points, else copies it there). Then the
// closing point's (or the last point's) direction becomes the first point's direction folded in, and is copied back
// to the first point. Sets the closed flag and returns the path.
// PS2RECOMP-QUIRK: sub.s / mul.s / add.s / sqrt.s / div.s as in the game (f0-f4, f20 = 0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x2879F8, PathClose, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the first point's position at +0, two directions at +0x10 / +0x20
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto copy8 = [&](uint32_t to, uint32_t from) { // ldl / ldr, sdl / sdr
        for (uint32_t b = 0; b < 8u; ++b)
            g.st8(to + b, g.ld8(from + b));
    };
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x70, 16}, {0x50, 18}, {0x40, 19}, {0x60, 17}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    stf(stackFrame.at(0x80), ctx->f[20]);
    saveRegister(0x30, 31, false);

    const uint32_t path = arg(ctx, 0);
    setReg(ctx, 18, path);
    const uint32_t segments = g.ld32(path + 0x18u);
    setReg(ctx, 17, segments);
    ctx->f[20] = 0.0f;
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4];
    const uint32_t first = stackFrame.at(0), closing = stackFrame.at(0x10), step = stackFrame.at(0x20);

    const uint32_t count = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(segments)});
    setReg(ctx, 19, count);
    uint32_t head = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(segments)});
    setReg(ctx, 16, head);
    uint32_t tail = call(rdram, ctx, runtime, 0x24A5B8u, {g.ld32(segments), count - 1u});
    copy8(first, head + 4u);
    f1 = ldf(tail + 8u);
    f0 = ldf(first + 4u);
    f2 = ldf(first);
    f0 = sub_s(f0, f1);
    stf(closing, f0);
    f1 = sub_s(ldf(tail + 4u), f2);
    stf(closing + 4u, f1);
    if (!(eq_s(f0, ctx->f[20]) && eq_s(f1, ctx->f[20])))
    {
        // append the closing point
        const uint32_t points = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(g.ld32(path + 0x18u))});
        setReg(ctx, 16, points);
        const uint32_t point = call(rdram, ctx, runtime, 0x24A270u, {g.ld32(g.ld32(path + 0x18u)), 0x30190u});
        const uint32_t previous = point - 0x18u;
        f3 = ldf(previous + 8u);
        stf(point + 4u, ldf(first));
        g.st32(point, 1);
        stf(point + 8u, ldf(first + 4u));
        f1 = sub_s(ldf(first + 4u), f3);
        stf(step, f1);
        f0 = sub_s(ldf(previous + 4u), ldf(first));
        stf(step + 4u, f0);
        f1 = add_s(mul_s(f1, f1), mul_s(f0, f0));
        f4 = sqrt_s(f1);
        f3 = f4;
        if (lt_s(ctx->f[20], f4))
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
            copy8(previous + 0xCu, point + 0xCu);
        else
        {
            // the previous point's direction: the sum of both, scaled by 1 / (old direction . sum)
            f1 = add_s(ldf(previous + 0xCu), f2);
            stf(step, f1);
            f2 = add_s(ldf(previous + 0x10u), ldf(point + 0x10u));
            stf(step + 4u, f2);
            f4 = 1.0f;
            f3 = add_s(mul_s(ldf(previous + 0xCu), f1), mul_s(ldf(previous + 0x10u), f2));
            f4 = div_s(f4, f3);
            stf(previous + 0xCu, mul_s(f1, f4));
            f0 = mul_s(ldf(step + 4u), f4);
            stf(previous + 0x10u, f0);
        }
        head = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(segments)});
        setReg(ctx, 16, head);
        tail = call(rdram, ctx, runtime, 0x24A5B8u, {g.ld32(segments), count});
    }
    // the first point's direction: the closing direction folded in the same way, copied to both
    f0 = ldf(tail + 0xCu);
    f2 = add_s(ldf(head + 0xCu), f0);
    stf(closing, f2);
    f1 = add_s(ldf(head + 0x10u), ldf(tail + 0x10u));
    stf(closing + 4u, f1);
    f4 = 1.0f;
    f3 = add_s(mul_s(ldf(head + 0xCu), f2), mul_s(ldf(head + 0x10u), f1));
    f4 = div_s(f4, f3);
    stf(tail + 0xCu, mul_s(f2, f4));
    f0 = mul_s(ldf(closing + 4u), f4);
    stf(tail + 0x10u, f0);
    copy8(head + 0xCu, tail + 0xCu);
    g.st32(segments + 8u, 1);

    for (const auto &r : kSaved)
        loadRegister(r.offset, r.n, true);
    loadRegister(0x30, 31, false);
    ctx->f[20] = ldf(stackFrame.at(0x80));
    return ret(ctx, path);
}
