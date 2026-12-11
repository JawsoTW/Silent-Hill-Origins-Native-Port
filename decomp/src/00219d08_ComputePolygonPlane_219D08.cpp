// 0x219D08 ComputePolygonPlane(polygon, planes): finds the plane of a polygon and links it to a shared plane.
// Polygon: 0x0 plane, 0x4 first vertex (vertex: 0x0 position, 0x10 next, a ring), 0x8 vertex count.
// Returns -1 with no vertices, -2 with fewer than 3. For each vertex the cross product of (next - next2) and
// (vertex - next2) is taken; the longest one, normalised, is the plane normal, and the vertex average gives the
// distance. The "summed" normal is only ever the last non-zero cross product, normalised and doubled (the game
// overwrites instead of adding); it and the normal must be non-zero or the result is -3. A plane in the list
// (0x0 head, 0x4 count; plane: 0x0 normal, 0xC distance, 0x10 next, 0x14 index) with nearly the same distance
// (squared difference under 1e-4) and normal (squared distance under 1e-6) is reused; otherwise a new one comes from
// the allocator (the function at 0x730FC8 + 0x118, kind 5) and goes on the front of the list. Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x219D08, ComputePolygonPlane, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t polygon = arg(ctx, 0), planes = arg(ctx, 1);
    const Frame frame(ctx, 0xF0);
    const int saves[6][2] = {{19, 0x90}, {20, 0x80}, {17, 0xB0}, {18, 0xA0}, {21, 0x70}, {16, 0xC0}};
    for (int k = 0; k < 6; ++k)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(saves[k][1]))), &ctx->r[saves[k][0]], 16);
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));
    g.stf(frame.at(0xE0), ctx->f[22]);
    g.stf(frame.at(0xD8), ctx->f[21]);
    g.stf(frame.at(0xD0), ctx->f[20]);

    uint32_t vertex = g.ld32(polygon + 4u);
    if (vertex == 0)
        return ret(ctx, static_cast<uint32_t>(-1));
    if (static_cast<int32_t>(g.ld32(polygon + 8u)) < 3)
        return ret(ctx, static_cast<uint32_t>(-2));

    const uint32_t sum = frame.at(0), best = frame.at(0x10), centre = frame.at(0x20);
    const uint32_t edgeA = frame.at(0x30), edgeB = frame.at(0x40), cross = frame.at(0x50);
    const auto memset12 = [&](uint32_t p) {
        setReg(ctx, 4, p);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0xCu);
        call(rdram, ctx, runtime, 0x3124F4u, {}); // memset(p, 0, 12)
    };
    const auto normalize = [&](uint32_t p) {
        setReg(ctx, 4, p);
        setReg(ctx, 5, p);
        call(rdram, ctx, runtime, 0x24EA20u, {}); // Vec3Normalize(p, p)
    };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8u, g.ld32(from + 8u));
    };

    // PS2RECOMP-QUIRK: float math and compares (add.s / sub.s / mul.s / div.s / neg.s / c.lt.s / c.eq.s / cvt.s.w)
    // round to nearest IEEE here; the EE FPU chops and has no NaN / Inf / denormals
    float longest = fbits(0xBF800000u); // -1
    memset12(sum);
    memset12(best);
    memset12(centre);
    const float zero = 0.0f;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(polygon + 8u)); ++i)
    {
        for (uint32_t k = 0; k < 12u; k += 4u)
            g.stf(centre + k, add_s(g.ldf(centre + k), g.ldf(vertex + k)));
        for (uint32_t k = 0; k < 12u; k += 4u)
        {
            const uint32_t next = g.ld32(vertex + 0x10u);
            g.stf(edgeA + k, sub_s(g.ldf(next + k), g.ldf(g.ld32(next + 0x10u) + k)));
        }
        for (uint32_t k = 0; k < 12u; k += 4u)
            g.stf(edgeB + k, sub_s(g.ldf(vertex + k), g.ldf(g.ld32(g.ld32(vertex + 0x10u) + 0x10u) + k)));
        const float ax = g.ldf(edgeA), ay = g.ldf(edgeA + 4u), az = g.ldf(edgeA + 8u);
        const float bx = g.ldf(edgeB), by = g.ldf(edgeB + 4u), bz = g.ldf(edgeB + 8u);
        g.stf(cross + 8u, sub_s(mul_s(ax, by), mul_s(ay, bx)));
        g.stf(cross + 4u, sub_s(mul_s(az, bx), mul_s(ax, bz)));
        g.stf(cross + 0u, sub_s(mul_s(ay, bz), mul_s(az, by)));
        setReg(ctx, 4, cross);
        call(rdram, ctx, runtime, 0x24EAA0u, {}); // Vec3Length(cross)
        const float length = ctx->f[0];
        if (lt_s(zero, length))
        {
            if (lt_s(longest, length))
            {
                longest = length;
                copy12(best, cross);
                normalize(best);
            }
            if (lt_s(zero, length))
            {
                normalize(cross);
                for (uint32_t k = 0; k < 12u; k += 4u)
                    g.stf(sum + k, add_s(g.ldf(cross + k), g.ldf(cross + k)));
            }
        }
        vertex = g.ld32(vertex + 0x10u);
    }
    normalize(sum);

    const auto lengthSq = [&](uint32_t p) {
        const float x = g.ldf(p), y = g.ldf(p + 4u), z = g.ldf(p + 8u);
        return add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z));
    };
    const float sumSq = lengthSq(sum);
    if (eq_s(sumSq, zero))
    {
        ctx->f[0] = sumSq;
        return ret(ctx, static_cast<uint32_t>(-3));
    }
    const float bestSq = lengthSq(best);
    if (eq_s(bestSq, zero))
    {
        ctx->f[0] = bestSq;
        return ret(ctx, static_cast<uint32_t>(-3));
    }

    const float inverse = div_s(1.0f, cvtsw(static_cast<int32_t>(g.ld32(polygon + 8u))));
    for (uint32_t k = 0; k < 12u; k += 4u)
        g.stf(centre + k, mul_s(g.ldf(centre + k), inverse));
    const float nx = g.ldf(best), ny = g.ldf(best + 4u), nz = g.ldf(best + 8u);
    const float distance = neg_s(add_s(add_s(mul_s(nx, g.ldf(centre)), mul_s(ny, g.ldf(centre + 4u))),
                                       mul_s(nz, g.ldf(centre + 8u))));

    // reuse a plane that is nearly the same
    for (uint32_t plane = g.ld32(planes); plane != 0; plane = g.ld32(plane + 0x10u))
    {
        float dd = sub_s(distance, g.ldf(plane + 0xCu));
        dd = mul_s(dd, dd);
        if (!lt_s(dd, fbits(0x38D1B717u))) // 1e-4
            continue;
        const float dx = sub_s(nx, g.ldf(plane)), dy = sub_s(ny, g.ldf(plane + 4u)), dz = sub_s(nz, g.ldf(plane + 8u));
        g.stf(edgeA, dx);
        g.stf(edgeA + 4u, dy);
        g.stf(edgeA + 8u, dz);
        const float dz2 = mul_s(dz, dz);
        ctx->f[0] = dz2;
        if (lt_s(add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), dz2), fbits(0x358637BEu))) // 1e-6
        {
            g.st32(polygon, plane);
            return ret(ctx, 0u);
        }
    }

    // a new plane on the front of the list
    setReg(ctx, 4, g.ld32(0x5C02C4u));
    setReg(ctx, 5, 5u);
    setReg(ctx, 6, 0x5C0000u);
    call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x118u), {});
    const uint32_t plane = static_cast<uint32_t>(reg64(ctx, 2));
    copy12(plane, best);
    g.stf(plane + 0xCu, distance);
    g.st32(plane + 0x10u, g.ld32(planes));
    g.st32(plane + 0x14u, g.ld32(planes + 4u));
    g.st32(planes, plane);
    g.st32(planes + 4u, g.ld32(planes + 4u) + 1u);
    g.st32(polygon, plane);
    return ret(ctx, 0u);
}
