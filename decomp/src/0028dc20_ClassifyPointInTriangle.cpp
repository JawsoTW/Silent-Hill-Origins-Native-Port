// 0x28DC20 ClassifyPointInTriangle(polygon, point, a, b, c): the nodes are ring nodes {next, vertex index} into the
// polygon's 2D points (+0x10). For each edge a -> b, b -> c, c -> a the side of the point is found with the edge's
// normalised normal (to.y - from.y, from.x - to.x) (0x24EAF0): 1 = in front (> 0), 2 = behind (< 0), 4 = on it.
// Returns 8 when the point is in front of all three edges, else 4 when it is on any edge, else 0x10.
// PS2RECOMP-QUIRK: float results round to the nearest float here, and c.lt.s follows IEEE rules (upper_fpu.h); the
// EE FPU chops (rounds toward zero) and has no NaN / Inf / denormals.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x28DC20, ClassifyPointInTriangle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xD0); // the game's stack frame: each edge's offset and normal at +0x00 / +0x10, +0x20 / ...
    const uint32_t polygon = arg(ctx, 0), point = arg(ctx, 1), a = arg(ctx, 2), b = arg(ctx, 3), c = arg(ctx, 4);
    auto position = [&](uint32_t node) { return g.ld32(polygon + 0x10u) + g.ld32(node + 4u) * 8u; };

    // the side of `point` for the edge from -> to; the first edge leaves f0 / f1 the other way round (as the game)
    auto side = [&](uint32_t from, uint32_t to, uint32_t at, bool firstEdge) {
        const uint32_t normal = stackFrame.at(at + 0x10u), offset = stackFrame.at(at);
        const uint32_t pf = position(from), pt = position(to);
        const float nx = sub_s(g.ldf(pt + 4u), g.ldf(pf + 4u));
        g.stf(normal, nx);
        const float ny = sub_s(g.ldf(pf), g.ldf(pt));
        g.stf(normal + 4u, ny);
        ctx->f[0] = firstEdge ? ny : g.ldf(pt);
        ctx->f[1] = firstEdge ? g.ldf(pt) : ny;
        setReg(ctx, 4, normal);
        setReg(ctx, 5, normal);
        setReg(ctx, 6, g.ld32(polygon + 0x10u));
        call(rdram, ctx, runtime, 0x24EAF0u);

        const uint32_t pf2 = position(from), pp = position(point);
        const float unitX = g.ldf(normal), unitY = g.ldf(normal + 4u);
        const float dx = sub_s(g.ldf(pf2), g.ldf(pp));
        g.stf(offset, dx);
        const float dy = sub_s(g.ldf(pf2 + 4u), g.ldf(pp + 4u));
        const float along = mul_s(dy, unitY);
        const float distance = add_s(mul_s(dx, unitX), along);
        g.stf(offset + 4u, dy);
        ctx->f[0] = dy;
        ctx->f[1] = g.ldf(pp + 4u);
        ctx->f[2] = distance;
        ctx->f[3] = along;
        ctx->f[4] = 0.0f;
        if (lt_s(0.0f, distance))
            return 1u;
        return lt_s(distance, 0.0f) ? 2u : 4u;
    };

    const uint32_t sideAB = side(a, b, 0x00, true);
    const uint32_t sideBC = side(b, c, 0x20, false);
    const uint32_t sideCA = side(c, a, 0x40, false);
    uint32_t result;
    if ((sideAB & sideBC & sideCA) == 1)
        result = 8;
    else
        result = ((sideAB | sideBC | sideCA) & 4) ? 4 : 0x10;
    return ret(ctx, result);
}
