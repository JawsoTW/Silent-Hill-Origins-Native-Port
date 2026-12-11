// 0x21A468 ClipPolygonBehind(poly, plane): clips a polygon (+4 first vertex of a circular list linked by +0x10,
// +8 vertex count; vertices x, y, z, +0xC flag) against a plane (normal, d), keeping what is in front. Each side
// is 0 on the plane (distance squared at most 1e-4), 1 in front, 2 behind. An edge that crosses gets a new vertex
// (0x21B348, flag -1) at the crossing; then the vertices behind are unlinked and freed (0x21B378). Returns 0, -1
// when the polygon has no vertices, -2 when a new vertex cannot be had.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x21A468, ClipPolygonBehind, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0), plane = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    for (uint32_t k = 0; k < 4; ++k)
        g.stf(frame.at(0x80u + k * 8u), ctx->f[20 + k]);

    // PS2RECOMP-QUIRK: float math (mul.s / add.s / sub.s / div.s) and compares (c.lt.s) round and compare by host
    // IEEE rules here; the EE FPU chops and has no NaN / infinity / denormals.
    const float eps = fbits(0x38D1B717u); // 1e-4
    const auto side = [&](float d) { return lt_s(eps, mul_s(d, d)) ? (lt_s(0.0f, d) ? 1u : 2u) : 0u; };
    // n.x * v.x + n.y * v.y + n.z * v.z (the sum before d, as the game leaves it in f0)
    const auto dot = [&](uint32_t v) {
        return add_s(add_s(mul_s(g.ldf(v), g.ldf(plane)), mul_s(g.ldf(v + 4u), g.ldf(plane + 4u))),
                     mul_s(g.ldf(v + 8u), g.ldf(plane + 8u)));
    };

    uint32_t cur = g.ld32(poly + 4u);
    if (cur == 0)
        return ret(ctx, static_cast<uint32_t>(-1));

    // cut every edge that crosses
    int32_t count = static_cast<int32_t>(g.ld32(poly + 8u));
    if (count > 0)
    {
        int32_t i = 0;
        do
        {
            const uint32_t next = g.ld32(cur + 0x10u);
            const float da = add_s(dot(cur), g.ldf(plane + 0xCu));
            const uint32_t sa = side(da);
            const float sum = dot(next);
            const float db = add_s(sum, g.ldf(plane + 0xCu));
            const uint32_t sb = side(db);
            ctx->f[0] = sum;
            if ((sa | sb) == 3)
            {
                call(rdram, ctx, runtime, 0x21B348u, {}); // new vertex
                const uint32_t v = static_cast<uint32_t>(reg64(ctx, 2));
                setReg(ctx, 4, v);
                if (v == 0)
                    return ret(ctx, static_cast<uint32_t>(-2));
                g.st32(v + 0x10u, next);
                g.st32(cur + 0x10u, v);
                const float t = div_s(db, sub_s(db, da));
                g.st32(poly + 8u, g.ld32(poly + 8u) + 1u);
                float last = 0.0f;
                for (uint32_t k = 0; k < 3; ++k)
                {
                    const float b = g.ldf(next + k * 4u);
                    last = mul_s(sub_s(g.ldf(cur + k * 4u), b), t);
                    g.stf(v + k * 4u, add_s(b, last));
                    if (k == 1)
                        g.st32(v + 0xCu, static_cast<uint32_t>(-1));
                }
                ctx->f[0] = last;
            }
            count = static_cast<int32_t>(g.ld32(poly + 8u));
            ++i;
            cur = g.ld32(cur + 0x10u);
        } while (i < count);
    }

    // unlink and free the vertices behind
    int32_t removed = 0;
    if (count > 0)
    {
        int32_t i = 0;
        uint32_t v = g.ld32(cur + 0x10u);
        for (;;)
        {
            const float d = add_s(dot(v), g.ldf(plane + 0xCu));
            ctx->f[0] = mul_s(d, d);
            setReg(ctx, 4, v);
            if (side(d) == 2)
            {
                g.st32(cur + 0x10u, g.ld32(v + 0x10u));
                call(rdram, ctx, runtime, 0x21B378u, {}); // free the vertex
                if (g.ld32(poly + 4u) == v)
                    g.st32(poly + 4u, cur);
                ++removed;
                count = static_cast<int32_t>(g.ld32(poly + 8u));
                if (++i >= count)
                    break;
                v = g.ld32(cur + 0x10u);
            }
            else
            {
                cur = v;
                if (++i >= count)
                    break;
                v = g.ld32(cur + 0x10u);
            }
        }
    }
    g.st32(poly + 8u, static_cast<uint32_t>(count - removed));
    ret(ctx, 0u);
}
