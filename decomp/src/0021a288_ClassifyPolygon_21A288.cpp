// 0x21A288 ClassifyPolygon(poly, plane): where a polygon (plane +0, vertex list +4 linked through +0x10, count +8)
// lies against a plane (normal +0..+8, d +0xC). Its own plane is 2 (on it). Each vertex's distance counts as on
// (squared under 1e-4), in front or behind, and is also tested against +-0.01. All on: 2 when the planes are within
// 0.99 of parallel either way, else as below. Only in front (and on) is 0, only behind is 1; otherwise none behind
// is 0, none in front 1, every vertex above -0.01 is 0, every vertex below +0.01 is 1, and anything else 3.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x21A288, ClassifyPolygon, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0), plane = arg(ctx, 1);
    const uint32_t own = g.ld32(poly);
    uint32_t v = g.ld32(poly + 4u);
    if (plane == own)
        return ret(ctx, 2u);

    // PS2RECOMP-QUIRK: float math (mul.s / add.s / sub.s) and compares (c.lt.s) round and compare by host IEEE
    // rules here; the EE FPU chops and has no NaN / infinity / denormals.
    const float nx = g.ldf(plane), ny = g.ldf(plane + 4u), nz = g.ldf(plane + 8u);
    const float dot = add_s(add_s(mul_s(nx, g.ldf(own)), mul_s(ny, g.ldf(own + 4u))), mul_s(nz, g.ldf(own + 8u)));
    bool parallel = lt_s(fbits(0x3F7D70A4u), dot); // 0.99
    const float minus99 = fbits(0xBF7D70A4u);
    if (lt_s(dot, minus99))
        parallel = true;
    ctx->f[0] = minus99;

    uint32_t flags = 0, front = 0, behind = 0, pastLow = 0, pastHigh = 0, n = 0;
    int32_t count = static_cast<int32_t>(g.ld32(poly + 8u));
    if (count > 0)
    {
        const float d = g.ldf(plane + 0xCu), zero = 0.0f, onEps = fbits(0x38D1B717u), slab = fbits(0x3C23D70Au);
        for (; count != 0; --count, v = g.ld32(v + 0x10u))
        {
            const float dist =
                add_s(add_s(add_s(mul_s(g.ldf(v), nx), mul_s(g.ldf(v + 4u), ny)), mul_s(g.ldf(v + 8u), nz)), d);
            if (lt_s(zero, dist))
                ++front;
            if (lt_s(dist, zero))
                ++behind;
            if (lt_s(mul_s(dist, dist), onEps))
                flags |= 1u; // on
            else if (lt_s(zero, dist))
                flags |= 2u;
            else
                flags |= 4u;
            ++n;
            if (lt_s(zero, add_s(dist, slab)))
                ++pastLow;
            const float high = sub_s(dist, slab);
            ctx->f[0] = high;
            if (lt_s(high, zero))
                ++pastHigh;
        }
    }
    if (flags == 1u && parallel)
        return ret(ctx, 2u);
    flags &= 6u;
    if (flags == 2u)
        return ret(ctx, 0u);
    if (flags == 4u)
        return ret(ctx, 1u);
    if (behind == 0)
        return ret(ctx, 0u);
    if (front == 0)
        return ret(ctx, 1u);
    if (pastLow == n)
        return ret(ctx, 0u);
    ret(ctx, pastHigh == n ? 1u : 3u);
}
