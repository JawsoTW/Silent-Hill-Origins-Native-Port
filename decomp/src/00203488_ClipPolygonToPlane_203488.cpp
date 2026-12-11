// 0x203488 ClipPolygonToPlane(poly, plane): keeps the part of a polygon (up to 16 points of 12 bytes, count +0xC0)
// in front of a plane (normal, distance +0xC). Returns 1 when no point is behind (unchanged) and 0 with the count
// cleared when none is in front; otherwise walks the edges of a copy on the stack, keeping points in front and
// adding the crossing point of each edge that goes through the plane (lerp by d0 / (d0 - d1)), and returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x203488, ClipPolygonToPlane, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0), plane = arg(ctx, 1);
    const Frame frame(ctx, 0x110);
    std::memcpy(mem(rdram, frame.at(0x100)), &ctx->r[16], 16);
    const uint32_t dist = frame.at(0), copies = frame.at(0x40);

    // PS2RECOMP-QUIRK: float math (mul.s / add.s / sub.s / div.s) and compares (c.lt.s) follow host IEEE rules here;
    // the EE FPU chops and has no NaN / infinity / denormals
    uint32_t front = 0, behind = 0;
    const int32_t count = static_cast<int32_t>(g.ld32(poly + 0xC0u));
    if (count > 0)
    {
        const float nd = g.ldf(plane + 0xCu), nx = g.ldf(plane), ny = g.ldf(plane + 4u), nz = g.ldf(plane + 8u);
        for (int32_t i = 0; i < count; ++i)
        {
            const uint32_t v = poly + static_cast<uint32_t>(i) * 12u;
            const float d = add_s(add_s(add_s(mul_s(nx, g.ldf(v)), mul_s(ny, g.ldf(v + 4u))), mul_s(nz, g.ldf(v + 8u))), nd);
            ctx->f[0] = d;
            g.stf(dist + static_cast<uint32_t>(i) * 4u, d);
            if (lt_s(0.0f, d))
                ++front;
            else
                ++behind;
        }
    }
    if (behind == 0)
    {
        ret(ctx, 1u);
        return;
    }
    if (front == 0)
    {
        g.st32(poly + 0xC0u, 0u);
        ret(ctx, 0u);
        return;
    }

    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t from = poly + static_cast<uint32_t>(i) * 12u, to = copies + static_cast<uint32_t>(i) * 12u;
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8u, g.ld32(from + 8u));
    }
    ctx->f[0] = g.ldf(dist);
    bool inFront = lt_s(0.0f, ctx->f[0]);
    uint32_t out = poly;
    const int32_t points = static_cast<int32_t>(g.ld32(poly + 0xC0u));
    g.st32(poly + 0xC0u, 0u);
    const auto setLo = [ctx](uint32_t v) {
        ctx->lo = sext(v);
        ctx->hi = 0;
    };
    for (int32_t i = 0; i < points; ++i)
    {
        const int32_t next = i + 1 != points ? i + 1 : 0;
        const float dNext = g.ldf(dist + static_cast<uint32_t>(next) * 4u);
        ctx->f[0] = dNext;
        const bool nextFront = lt_s(0.0f, dNext);
        setLo(static_cast<uint32_t>(i) * 12u);
        if (inFront)
        {
            const uint32_t from = copies + static_cast<uint32_t>(i) * 12u;
            const uint64_t xy = g.ldu64(from);
            const uint32_t z = g.ld32(from + 8u);
            g.stu64(out, xy);
            g.st32(out + 8u, z);
            out += 12u;
            g.st32(poly + 0xC0u, g.ld32(poly + 0xC0u) + 1u);
        }
        setLo(static_cast<uint32_t>(next) * 12u);
        if (inFront != nextFront)
        {
            const uint32_t nv = copies + static_cast<uint32_t>(next) * 12u, cv = copies + static_cast<uint32_t>(i) * 12u;
            setLo(static_cast<uint32_t>(i) * 12u);
            const float d0 = g.ldf(dist + static_cast<uint32_t>(i) * 4u);
            const float t = div_s(d0, sub_s(d0, dNext));
            const float z = add_s(g.ldf(cv + 8u), mul_s(sub_s(g.ldf(nv + 8u), g.ldf(cv + 8u)), t));
            const float x = add_s(g.ldf(cv), mul_s(sub_s(g.ldf(nv), g.ldf(cv)), t));
            const float dy = mul_s(sub_s(g.ldf(nv + 4u), g.ldf(cv + 4u)), t);
            const float y = add_s(g.ldf(cv + 4u), dy);
            g.stf(out + 8u, z);
            g.stf(out, x);
            g.stf(out + 4u, y);
            ctx->f[0] = dy;
            out += 12u;
            g.st32(poly + 0xC0u, g.ld32(poly + 0xC0u) + 1u);
        }
        inFront = nextFront;
    }
    ret(ctx, 1u);
}
