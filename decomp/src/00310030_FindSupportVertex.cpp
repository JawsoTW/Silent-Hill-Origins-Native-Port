// 0x310030 FindSupportVertex (mesh, dir, start, &best; f12 = good enough): hill-climbs the mesh's vertices (+4, 12 bytes each; +0x1C of them) for the
// largest dot product with dir: from start (0 when out of range) steps to the best neighbour (vertex adjacency offsets +8,
// edge list +0x18, edges +0x14 with the other vertex at +6, skipping the vertex it came from) until nothing improves, the
// dot passes f12 or count + 2 steps are done; *best = the vertex; f0 = its dot
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x310030, FindSupportVertex, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0), dir = arg(ctx, 1), bestOut = arg(ctx, 3);
    const float enough = ctx->f[12];
    const uint32_t count = g.ld16(mesh + 0x1C), verts = g.ld32(mesh + 4);
    const uint32_t start = arg(ctx, 2) & 0xFFFF;
    uint32_t best = start < count ? start : 0;
    auto dot = [&](uint32_t vi) {
        const uint32_t v = vi * 12 + verts;
        const float x = mul_s(g.ldf(dir), g.ldf(v)), y = mul_s(g.ldf(dir + 4), g.ldf(v + 4)), z = mul_s(g.ldf(dir + 8), g.ldf(v + 8));
        return add_s(add_s(x, y), z);
    };
    float bestDot = dot(best);
    const uint32_t steps = (count + 2) & 0xFFFF;
    uint64_t v0 = count + 2; // what the game leaves in v0
    if (steps != 0 && steps != best && !lt_s(enough, bestDot))
    {
        const uint32_t adj = g.ld32(mesh + 8);
        uint32_t at = steps; // (the game starts "the vertex it came from" at the step count)
        for (uint32_t step = 0;;)
        {
            const uint32_t from = at;
            at = best;
            const uint32_t n = (g.ld16(adj + at * 2 + 2) - g.ld16(adj + at * 2)) & 0xFFFF;
            if (n != 0)
            {
                const uint32_t list = g.ld32(mesh + 0x18), edges = g.ld32(mesh + 0x14);
                const uint32_t first = g.ld16(g.ld32(mesh + 8) + at * 2);
                for (uint32_t k = 0; k < n; k = (k + 1) & 0xFFFF)
                {
                    const uint32_t other = g.ld16(edges + g.ld16(list + (first + k) * 2) * 12 + 6);
                    if (other == from)
                        continue;
                    const float d = dot(other);
                    if (lt_s(bestDot, d))
                    {
                        bestDot = d;
                        best = other;
                    }
                }
            }
            step = (step + 1) & 0xFFFF;
            if (step >= steps)
            {
                v0 = 0;
                break;
            }
            v0 = 1;
            if (at == best || lt_s(enough, bestDot))
                break;
        }
    }
    g.st16(bestOut, static_cast<uint16_t>(best));
    ctx->f[0] = bestDot;
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
