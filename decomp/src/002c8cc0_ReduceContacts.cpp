// 0x2C8CC0 ReduceContacts(in, count, sort, out, maxOut, f12 scale): merges the contact manifolds of a body pair.
// A manifold is 0xE0 bytes: +0 the normal, +0xC up to 4 points of 0x28 bytes (position, depth +0xC, ...), +0xAC
// the point count, +0xB0 kept by the output, +0xCC / +0xCD two bits per point, +0xD8 an index and +0xDC a link.
// One manifold (or all points in one): it is copied to out (out +0xB0 kept) and its first point's bits repeated
// for each point; returns 1. Otherwise (after 0x2C8238(in, count, scale) when sort is set) manifolds with points
// are grouped: one joins the first group whose first manifold has a normal within gp-0x7DEC (dot product) and
// whose plane is within scale * gp-0x7DE8 of its first point (either way); up to maxOut groups (out +0xD8 the
// first manifold, the others linked by +0xDC). A one-manifold group is copied as it is. Otherwise the normal is
// the normalized (0x2B4830) point-weighted sum of the normals; with up to 4 points the group's points are all
// kept (but those within scale * gp-0x7DE0 of one already in); with more, the points farthest both ways along
// the axis from the deepest point to the centroid and along normal x that axis are kept (each unless within
// scale * gp-0x7DE4 of one already in), the first one's manifold giving the rest.
// Returns the group count (0 when nothing is in).
// 0x170-byte frame: the normal sum +0, the point sum +0x10, a plane offset +0x20, the axis +0x30, the deepest
// point / the second axis +0x40, the chosen manifolds / points +0x50..+0x60.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"

namespace
{
const uint32_t kSize = 0xE0u, kPoint = 0x28u;

void copyBytes(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from, uint32_t n)
{
    for (uint32_t o = 0; o < n; o += 8u)
    {
        const uint64_t v = g.ld64(from + o);
        g.st64(to + o, v);
    }
}
void copy12(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint64_t xy = g.ld64(from);
    const uint32_t z = g.ld32(from + 8u);
    g.st64(to, xy);
    g.st32(to + 8u, z);
}
// Copies a whole manifold, keeping the destination's +0xB0.
void copyManifold(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint32_t kept = g.ld32(to + 0xB0u);
    copyBytes(g, to, from, kSize);
    g.st32(to + 0xB0u, kept);
}
// Repeats the first point's two bits (in +0xCC and +0xCD) for each point.
void repeatBits(const ps2x_decomp::Guest &g, uint32_t m)
{
    const uint32_t n = g.ld32(m + 0xACu);
    if (!(1u < n))
        return;
    uint32_t a = g.ld8(m + 0xCCu), b = g.ld8(m + 0xCDu);
    for (uint32_t i = 1; i < n; ++i)
    {
        a |= a << 2;
        b |= b << 2;
    }
    g.st8(m + 0xCCu, static_cast<uint8_t>(a));
    g.st8(m + 0xCDu, static_cast<uint8_t>(b));
}
}

PS2X_DECOMP(0x2C8CC0, ReduceContacts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t in = arg(ctx, 0), count = arg(ctx, 1), out = arg(ctx, 3), maxOut = arg(ctx, 4);
    const bool sort = arg(ctx, 2) != 0;
    const float scale = ctx->f[12];
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x170);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    const uint32_t savedAt[9] = {0x120u, 0x110u, 0x100u, 0xF0u, 0xE0u, 0xD0u, 0xC0u, 0xB0u, 0xA0u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x90u, reg64(ctx, 31));
    const uint32_t savedF[7] = {22, 26, 25, 24, 23, 21, 20};
    for (int i : savedF)
        g.stf(sp + 0x130u + (i - 20) * 8u, ctx->f[i]);
    const auto finish = [&](uint32_t result) {
        setReg(ctx, 2, result);
        for (int i = 0; i < 9; ++i)
        {
            const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
            std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
        }
        setReg64(ctx, 31, g.ld64(sp + 0x90u));
        for (int i : savedF)
            ctx->f[i] = g.ldf(sp + 0x130u + (i - 20) * 8u);
        retVoid(ctx);
    };
    const auto ufloat = [](uint32_t v) {
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        const float h = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
        return add_s(h, h);
    };
    const auto record = [&](uint32_t base, uint32_t i) { return base + i * kSize; };

    g.st32(sp + 0x50u, 0);
    if (count == 0 || maxOut == 0)
        return finish(0);
    if (count == 1)
    {
        if (g.ld32(in + 0xACu) == 0)
            return finish(0);
        copyManifold(g, out, in);
        repeatBits(g, out);
        return finish(1);
    }
    if (sort)
    {
        ctx->f[12] = scale;
        call(rdram, ctx, runtime, 0x2C8238u);
    }
    // All the points in one manifold: that one is the answer.
    uint32_t total = 0, last = 0;
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t n = g.ld32(record(in, i) + 0xACu);
        if (n != 0)
        {
            total += n;
            last = i;
        }
    }
    if (total == 0)
        return finish(0);
    if (total == g.ld32(record(in, last) + 0xACu))
    {
        copyManifold(g, out, record(in, last));
        repeatBits(g, out);
        return finish(1);
    }

    // Group the manifolds by normal and plane.
    uint32_t groups = 0;
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t m = record(in, i);
        if (g.ld32(m + 0xACu) == 0)
            continue;
        uint32_t k = 0;
        if (groups != 0)
        {
            const float cosLimit = g.ldf(gp - 0x7DECu), planeK = g.ldf(gp - 0x7DE8u);
            const float nx = g.ldf(m), ny = g.ldf(m + 4u), nz = g.ldf(m + 8u);
            for (; k < groups; ++k)
            {
                const uint32_t first = record(in, g.ld32(record(out, k) + 0xD8u));
                ctx->f[0] = add_s(add_s(mul_s(nx, g.ldf(first)), mul_s(ny, g.ldf(first + 4u))), mul_s(nz, g.ldf(first + 8u)));
                if (!lt_s(cosLimit, ctx->f[0]))
                    continue;
                const float dx = sub_s(g.ldf(m + 0xCu), g.ldf(first + 0xCu));
                g.stf(sp + 0x20u, dx);
                const float dy = sub_s(g.ldf(m + 0x10u), g.ldf(first + 0x10u));
                g.stf(sp + 0x24u, dy);
                const float dz = sub_s(g.ldf(m + 0x14u), g.ldf(first + 0x14u));
                g.stf(sp + 0x28u, dz);
                const float limit = mul_s(scale, planeK);
                const bool onMine = lt_s(abs_s(add_s(add_s(mul_s(g.ldf(m), dx), mul_s(g.ldf(m + 4u), dy)), mul_s(g.ldf(m + 8u), dz))), limit);
                ctx->f[0] = abs_s(add_s(add_s(mul_s(g.ldf(first), dx), mul_s(g.ldf(first + 4u), dy)), mul_s(g.ldf(first + 8u), dz)));
                const bool onTheirs = lt_s(ctx->f[0], limit);
                if (onMine || onTheirs)
                {
                    g.st32(m + 0xDCu, g.ld32(first + 0xDCu));
                    g.st32(first + 0xDCu, m);
                    break;
                }
            }
        }
        if (k == groups && groups < maxOut)
        {
            g.st32(record(out, groups) + 0xD8u, i);
            ++groups;
            g.st32(m + 0xDCu, 0);
        }
    }
    if (groups == 0)
        return finish(0);

    // Points closer than limit (Manhattan) to one of the n points at q are left out; the last distance is left in
    // f0. (The game's loop is unrolled by 4, and its 4-at-a-time part, which leaves only the z part in f0, is never
    // reached: a group's output has at most 3 points before one is added.)
    const auto nearAny = [&](uint32_t p, uint32_t q, uint32_t n, float limit) {
        const float px = g.ldf(p), py = g.ldf(p + 4u), pz = g.ldf(p + 8u);
        for (uint32_t k = 0; k < n; ++k, q += kPoint)
        {
            const float adz = abs_s(sub_s(pz, g.ldf(q + 8u)));
            const float d = add_s(add_s(abs_s(sub_s(px, g.ldf(q))), abs_s(sub_s(py, g.ldf(q + 4u)))), adz);
            ctx->f[0] = d;
            if (lt_s(d, limit))
                return true;
        }
        return false;
    };
    // Appends point p of manifold from to the group's output (its bits moved up to the new slot), unless near one.
    const auto addPoint = [&](uint32_t o, uint32_t from, uint32_t p, float limit) {
        const uint32_t bitsA = g.ld8(from + 0xCCu), bitsB = g.ld8(from + 0xCDu);
        const uint32_t n = g.ld32(o + 0xACu);
        if (n != 0 && nearAny(p, o + 0xCu, n, limit))
            return;
        copyBytes(g, o + 0xCu + n * kPoint, p, kPoint);
        const uint32_t shift = (n * 2u) & 0x1Fu;
        g.st8(o + 0xCCu, static_cast<uint8_t>(g.ld8(o + 0xCCu) | (bitsA << shift)));
        g.st8(o + 0xCDu, static_cast<uint8_t>(g.ld8(o + 0xCDu) | (bitsB << shift)));
        g.st32(o + 0xACu, g.ld32(o + 0xACu) + 1u);
    };

    uint32_t maxAlong = 0, maxAcross = 0, minAcross = 0; // the chosen manifolds (s7, fp, t9), kept between groups
    const float one = 1.0f;
    for (uint32_t k = 0; k < groups; ++k)
    {
        const uint32_t o = record(out, k);
        const uint32_t first = record(in, g.ld32(o + 0xD8u));
        if (g.ld32(first + 0xDCu) == 0)
        {
            copyManifold(g, o, first);
            repeatBits(g, o);
            continue;
        }
        // The group's normal (point-weighted), point sum and deepest point.
        uint32_t points = 0;
        for (uint32_t m = first; m != 0; m = g.ld32(m + 0xDCu))
            points += g.ld32(m + 0xACu);
        float deepest = g.ldf(0x6B3B48u);
        for (int c = 0; c < 3; ++c)
        {
            g.st32(sp + 8u - c * 4u, 0);
            g.st32(sp + 0x18u - c * 4u, 0);
        }
        for (uint32_t m = first; m != 0; m = g.ld32(m + 0xDCu))
        {
            const uint32_t n = g.ld32(m + 0xACu);
            for (uint32_t c = 0; c < 3; ++c)
            {
                ctx->f[0] = mul_s(g.ldf(m + c * 4u), ufloat(n));
                g.stf(sp + c * 4u, add_s(g.ldf(sp + c * 4u), ctx->f[0]));
            }
            for (uint32_t i = 0; i < n; ++i)
            {
                const uint32_t p = m + 0xCu + i * kPoint;
                for (uint32_t c = 0; c < 3; ++c)
                    g.stf(sp + 0x10u + c * 4u, add_s(g.ldf(sp + 0x10u + c * 4u), g.ldf(p + c * 4u)));
                ctx->f[0] = g.ldf(p + 0xCu);
                if (lt_s(ctx->f[0], deepest))
                {
                    copy12(g, sp + 0x40u, p);
                    deepest = ctx->f[0];
                }
            }
        }
        setReg(ctx, 4, sp);
        setReg(ctx, 5, sp);
        call(rdram, ctx, runtime, 0x2B4830u);
        for (uint32_t c = 0; c < 3; ++c)
        {
            const float inv = div_s(one, ufloat(points));
            ctx->f[0] = g.ldf(sp + 0x10u + c * 4u);
            g.stf(sp + 0x10u + c * 4u, mul_s(ctx->f[0], inv));
        }

        if (points < 5u)
        {
            // Keep every point (but near duplicates).
            copyManifold(g, o, first);
            const float dupK = g.ldf(gp - 0x7DE0u);
            for (uint32_t m = g.ld32(first + 0xDCu); m != 0; m = g.ld32(m + 0xDCu))
            {
                const uint32_t n = g.ld32(m + 0xACu);
                for (uint32_t i = 0; i < n; ++i)
                    addPoint(o, m, m + 0xCu + i * kPoint, mul_s(scale, dupK));
            }
            copy12(g, o, sp);
            continue;
        }

        // More than 4: the axis from the deepest point to the centroid, and the normal x that axis.
        const float ax = sub_s(g.ldf(sp + 0x10u), g.ldf(sp + 0x40u));
        const float ay = sub_s(g.ldf(sp + 0x14u), g.ldf(sp + 0x44u));
        const float az = sub_s(g.ldf(sp + 0x18u), g.ldf(sp + 0x48u));
        g.stf(sp + 0x30u, ax);
        g.stf(sp + 0x34u, ay);
        g.stf(sp + 0x38u, az);
        ctx->f[0] = abs_s(az);
        if (lt_s(add_s(add_s(abs_s(ax), abs_s(ay)), ctx->f[0]), fbits(0x00800000u)))
            g.stf(sp + 0x30u, one);
        const float nx = g.ldf(sp), ny = g.ldf(sp + 4u), nz = g.ldf(sp + 8u);
        const float dx = g.ldf(sp + 0x30u), dy = g.ldf(sp + 0x34u), dz = g.ldf(sp + 0x38u);
        const float cx = sub_s(mul_s(ny, dz), mul_s(nz, dy));
        const float cz = sub_s(mul_s(nx, dy), mul_s(ny, dx));
        ctx->f[0] = mul_s(nx, dz);
        const float cy = sub_s(mul_s(nz, dx), ctx->f[0]);
        g.stf(sp + 0x40u, cx);
        g.stf(sp + 0x48u, cz);
        g.stf(sp + 0x44u, cy);
        float maxA = g.ldf(0x6B3B4Cu), maxC = maxA, minC = g.ldf(0x6B3B48u);
        ctx->f[14] = minC; // the smallest along the axis
        for (uint32_t m = first; m != 0; m = g.ld32(m + 0xDCu))
        {
            const uint32_t n = g.ld32(m + 0xACu);
            if (n == 0)
                continue;
            ctx->f[15] = dz;
            ctx->f[13] = cx;
            ctx->f[12] = cy;
            for (uint32_t i = 0; i < n; ++i)
            {
                const uint32_t p = m + 0xCu + i * kPoint;
                const float px = g.ldf(p), py = g.ldf(p + 4u), pz = g.ldf(p + 8u);
                const float along = add_s(add_s(mul_s(dx, px), mul_s(dy, py)), mul_s(dz, pz));
                if (lt_s(maxA, along))
                {
                    g.st32(sp + 0x54u, i);
                    maxA = along;
                    maxAlong = m;
                }
                if (lt_s(along, ctx->f[14]))
                {
                    g.st32(sp + 0x50u, m);
                    ctx->f[14] = along;
                    g.st32(sp + 0x58u, i);
                }
                ctx->f[0] = add_s(add_s(mul_s(cx, px), mul_s(cy, py)), mul_s(cz, pz));
                if (lt_s(maxC, ctx->f[0]))
                {
                    g.st32(sp + 0x5Cu, i);
                    maxC = ctx->f[0];
                    maxAcross = m;
                }
                if (lt_s(ctx->f[0], minC))
                {
                    g.st32(sp + 0x60u, i);
                    minC = ctx->f[0];
                    minAcross = m;
                }
            }
        }
        // The farthest along the axis first (its manifold gives the rest), then the others unless the same point.
        const uint32_t iAlong = g.ld32(sp + 0x54u);
        copyManifold(g, o, maxAlong);
        copy12(g, o, sp);
        copyBytes(g, o + 0xCu, maxAlong + 0xCu + iAlong * kPoint, kPoint);
        g.st32(o + 0xACu, 1);
        const float limit = mul_s(scale, g.ldf(gp - 0x7DE4u));
        const auto same = [&](uint32_t m, uint32_t i, uint32_t m2, uint32_t i2) { return m == m2 && i == i2; };
        const uint32_t iAcross = g.ld32(sp + 0x5Cu);
        if (!same(maxAcross, iAcross, maxAlong, iAlong))
        {
            const uint32_t bitsA = g.ld8(maxAcross + 0xCCu), bitsB = g.ld8(maxAcross + 0xCDu);
            const uint32_t p = maxAcross + 0xCu + iAcross * kPoint;
            float d = abs_s(sub_s(g.ldf(p), g.ldf(o + 0xCu)));
            d = add_s(d, abs_s(sub_s(g.ldf(p + 4u), g.ldf(o + 0x10u))));
            ctx->f[0] = g.ldf(o + 0x14u);
            d = add_s(d, abs_s(sub_s(g.ldf(p + 8u), ctx->f[0])));
            if (!lt_s(d, limit))
            {
                copyBytes(g, o + 0x34u, p, kPoint);
                g.st8(o + 0xCCu, static_cast<uint8_t>(g.ld8(o + 0xCCu) | (bitsA << 2)));
                g.st8(o + 0xCDu, static_cast<uint8_t>(g.ld8(o + 0xCDu) | (bitsB << 2)));
                g.st32(o + 0xACu, g.ld32(o + 0xACu) + 1u);
            }
        }
        const uint32_t minAlong = g.ld32(sp + 0x50u), iMin = g.ld32(sp + 0x58u);
        if (!same(minAlong, iMin, maxAlong, iAlong) && !same(minAlong, iMin, maxAcross, iAcross))
            addPoint(o, minAlong, minAlong + 0xCu + iMin * kPoint, limit);
        const uint32_t iMinC = g.ld32(sp + 0x60u);
        if (!same(minAcross, iMinC, maxAlong, iAlong) && !same(minAcross, iMinC, maxAcross, iAcross) &&
            !same(minAcross, iMinC, g.ld32(sp + 0x50u), g.ld32(sp + 0x58u)))
            addPoint(o, minAcross, minAcross + 0xCu + iMinC * kPoint, limit);
    }
    return finish(groups);
}
