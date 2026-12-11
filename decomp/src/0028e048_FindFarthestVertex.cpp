// 0x28E048 FindFarthestVertex(polygon): for the polygon's ring of nodes {next, vertex index} (+4 = a node, the 2D
// points {x, y} at +0x10), takes the edge from the node at +4 (a) to the node two after it (c) and returns the node
// (from the third after a, up to a) that 0x28DC20(polygon, node, a, b, c) classes as 8 (inside) and is farthest
// from the edge along its normalised normal (a.y - c.y, c.x - a.x) (0x24EAF0); only distances above 0 count.
// Returns 0 when there is no such node.
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x28E048, FindFarthestVertex, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: the normal at +0x10, the last offset at +0
    const uint32_t polygon = arg(ctx, 0);
    const float savedF20 = ctx->f[20];
    const uint32_t a = g.ld32(polygon + 4u);
    const uint32_t b = g.ld32(a);
    const uint32_t c = g.ld32(b);
    auto point = [&](uint32_t node) { return g.ld32(polygon + 0x10u) + g.ld32(node + 4u) * 8u; };

    float farthest = 0.0f;
    ctx->f[20] = farthest;
    uint32_t best = 0;
    for (uint32_t node = g.ld32(c); node != a; node = g.ld32(node))
    {
        setReg(ctx, 4, polygon);
        setReg(ctx, 5, node);
        setReg(ctx, 6, a);
        setReg(ctx, 7, b);
        setReg(ctx, 8, c);
        if (call(rdram, ctx, runtime, 0x28DC20u) != 8)
            continue;
        // the edge's normal, normalised in place
        const uint32_t normal = stackFrame.at(0x10);
        const uint32_t pa = point(a), pc = point(c);
        const float nx = sub_s(g.ldf(pa + 4u), g.ldf(pc + 4u));
        g.stf(normal, nx);
        const float ny = sub_s(g.ldf(pc), g.ldf(pa));
        g.stf(normal + 4u, ny);
        ctx->f[0] = g.ldf(pa); // what the game leaves in f0 / f1
        ctx->f[1] = ny;
        setReg(ctx, 4, normal);
        setReg(ctx, 5, normal);
        setReg(ctx, 6, g.ld32(polygon + 0x10u));
        call(rdram, ctx, runtime, 0x24EAF0u);
        // distance of this node from the edge: (c - node) . normal
        const uint32_t pc2 = point(c), pn = point(node);
        const float unitX = g.ldf(normal), unitY = g.ldf(normal + 4u);
        ctx->f[0] = g.ldf(pn);
        const float dx = sub_s(g.ldf(pc2), ctx->f[0]);
        g.stf(stackFrame.at(0), dx);
        ctx->f[0] = g.ldf(pn + 4u);
        const float dy = sub_s(g.ldf(pc2 + 4u), ctx->f[0]);
        const float along = mul_s(dy, unitY);
        const float distance = add_s(mul_s(dx, unitX), along);
        ctx->f[1] = dy;
        ctx->f[2] = distance;
        ctx->f[3] = along;
        ctx->f[4] = unitX;
        const bool farther = lt_s(farthest, distance);
        g.stf(stackFrame.at(4), dy);
        if (farther)
        {
            farthest = distance;
            ctx->f[20] = farthest;
            best = node;
        }
    }
    ctx->f[20] = savedF20;
    return ret(ctx, best);
}
