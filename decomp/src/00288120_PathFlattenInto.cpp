// 0x288120 PathFlattenInto(path, source): appends the source point set {points +0, count +4 (-1: +0 is a growable
// array), closed +8} to the 2D path (path[0]: growable array of 0x18-byte points {type +0, x +4, y +8, direction
// +0xC, distance +0x14}) with its curves flattened. The flattening tolerance comes from 0x287950 (kept at 0x706AB0),
// the depth from 0x706AB8. A curve point (type 2) takes the previous point, itself and the next two as a Bezier curve
// (on the stack) for 0x287D88 and uses up three points; a line point (type 1) is appended with the unit direction
// from the path's previous point and the distance so far, folded into the previous point's direction as in 0x2879F8
// (copied there for the path's second point); any other point is copied as it is. A closed source closes the path
// (0x2879F8). Returns the path.
// PS2RECOMP-QUIRK: sub.s / mul.s / add.s / sqrt.s / div.s / c.lt.s as in the game (f0-f3, f20 = 1, f21 = 0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x288120, PathFlattenInto, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xE0);
    const uint32_t path = arg(ctx, 0), source = arg(ctx, 1);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x90, 19}, {0x70, 21}, {0xC0, 16}, {0xB0, 17},
                                                             {0xA0, 18}, {0x80, 20}, {0x60, 22}, {0x50, 23},
                                                             {0x40, 30}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x30, 31, false);
    stf(stackFrame.at(0xD8), ctx->f[21]);
    stf(stackFrame.at(0xD0), ctx->f[20]);
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3];
    setReg(ctx, 19, path);
    setReg(ctx, 21, source);

    call(rdram, ctx, runtime, 0x287950u, {});
    stf(0x706AB0u, f0);
    uint32_t point = g.ld32(source + 4u) == 0xFFFFFFFFu ? call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(source)})
                                                        : g.ld32(source);
    setReg(ctx, 16, point);
    const int32_t count = static_cast<int32_t>(g.ld32(source + 4u) == 0xFFFFFFFFu
                                                   ? call(rdram, ctx, runtime, 0x24A530u, {g.ld32(source)})
                                                   : g.ld32(source + 4u));
    setReg(ctx, 22, static_cast<uint32_t>(count));
    setReg(ctx, 18, 0);
    if (count > 0)
    {
        ctx->f[21] = 0.0f;
        setReg(ctx, 30, 2);
        ctx->f[20] = 1.0f;
        setReg(ctx, 23, 1);
        const uint32_t curve = stackFrame.at(0), step = stackFrame.at(0x20);
        for (int32_t i = 0; i < count; ++i, point += 0x18u)
        {
            setReg(ctx, 18, static_cast<uint32_t>(i));
            setReg(ctx, 16, point);
            const uint32_t type = g.ld32(point);
            setReg(ctx, 17, type);
            if (type == 2)
            {
                // the curve: the previous point, this one and the next two
                copy8(curve, point - 0x14u);
                i += 2;
                setReg(ctx, 18, static_cast<uint32_t>(i));
                copy8(curve + 8u, point + 4u);
                copy8(curve + 0x10u, point + 0x1Cu);
                copy8(curve + 0x18u, point + 0x34u);
                setReg64(ctx, 7, g.ld32(point + 0x34u) | static_cast<uint64_t>(g.ld32(point + 0x38u)) << 32);
                call(rdram, ctx, runtime, 0x287D88u, {path, curve, g.ld32(0x7063B0u + 0x708u)});
                point += 0x30u;
            }
            else if (type == 1)
            {
                const uint32_t points = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(path)});
                setReg(ctx, 20, points);
                const uint32_t added = call(rdram, ctx, runtime, 0x24A270u, {g.ld32(path), 0x30190u});
                const uint32_t previous = added - 0x18u;
                f0 = ldf(point + 4u);
                f2 = ldf(previous + 8u);
                stf(added + 4u, f0);
                g.st32(added, type);
                f0 = ldf(point + 8u);
                stf(added + 8u, f0);
                f1 = sub_s(ldf(point + 8u), f2);
                stf(step, f1);
                f2 = ldf(point + 4u);
                f0 = sub_s(ldf(previous + 4u), f2);
                stf(step + 4u, f0);
                f1 = sqrt_s(add_s(mul_s(f1, f1), mul_s(f0, f0)));
                f3 = f1;
                if (lt_s(ctx->f[21], f1))
                    f1 = div_s(ctx->f[20], f1);
                f2 = mul_s(ldf(step), f1);
                stf(added + 0xCu, f2);
                f0 = mul_s(ldf(step + 4u), f1);
                stf(added + 0x10u, f0);
                stf(added + 0x14u, add_s(ldf(previous + 0x14u), f3));
                if (static_cast<int32_t>(points) < 2)
                    copy8(previous + 0xCu, added + 0xCu);
                else
                {
                    // the previous point's direction: the sum of both, scaled by 1 / (old direction . sum)
                    f3 = add_s(ldf(previous + 0xCu), f2);
                    stf(step, f3);
                    f1 = add_s(ldf(previous + 0x10u), ldf(added + 0x10u));
                    stf(step + 4u, f1);
                    f0 = add_s(mul_s(ldf(previous + 0xCu), f3), mul_s(ldf(previous + 0x10u), f1));
                    f1 = div_s(ctx->f[20], f0);
                    f3 = mul_s(f3, f1);
                    stf(previous + 0xCu, f3);
                    f0 = mul_s(ldf(step + 4u), f1);
                    stf(previous + 0x10u, f0);
                }
            }
            else
            {
                const uint32_t added = call(rdram, ctx, runtime, 0x24A270u, {g.ld32(path), 0x301A1u});
                for (uint32_t b = 0; b < 0x18u; ++b)
                    g.st8(added + b, g.ld8(point + b));
            }
        }
    }
    if (g.ld32(source + 8u) != 0)
        call(rdram, ctx, runtime, 0x2879F8u, {path});
    for (const auto &r : kSaved)
        loadRegister(r.offset, r.n, true);
    loadRegister(0x30, 31, false);
    ctx->f[21] = ldf(stackFrame.at(0xD8));
    ctx->f[20] = ldf(stackFrame.at(0xD0));
    return ret(ctx, path);
}
