// 0x2C6AA0 RemoveCheapestPoint_2C6AA0(points, costs, count): one step of simplifying a closed outline: points
// are 12 bytes (x, y, z), costs[i] the cost of dropping point i, -1 for points already dropped. The live point
// with the smallest cost (below the constant at 0x6B3B38; the first one wins ties) is dropped (cost -1). Then the
// live neighbours around it are found, wrapping round: next and the one after (next2), prev and the one before
// (prev2). prev's cost becomes |(prev - prev2) x (next - prev2)|^2 / (|next - prev2|^4 + 1) and next's cost |(next
// - prev) x (next2 - prev)|^2 / (|next2 - prev|^4 + 1); the differences and cross products stay on the stack as
// the game leaves them. Returns 1, or 0 when no point was live; f0 is left at the last value the game used.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2C6AA0, RemoveCheapestPoint_2C6AA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t points = arg(ctx, 0), costs = arg(ctx, 1), count = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    auto at = [&](uint32_t off) { return frame.at(off); };
    auto cost = [&](uint32_t i) { return g.ldf(costs + 4 * i); };
    auto dropped = [&](float c) { return setCC(ctx, FPU_C_EQ_S(c, -1.0f)); };
    // the cheapest live point
    float best = g.ldf(0x6B3B38u);
    uint32_t cheapest = count;
    for (uint32_t i = 0; i < count; ++i)
    {
        const float c = cost(i);
        ctx->f[0] = c;
        if (!dropped(c) && setCC(ctx, FPU_C_LT_S(c, best)))
        {
            best = c;
            cheapest = i;
        }
    }
    if (cheapest == count)
    {
        ret(ctx, 0);
        return;
    }
    g.stf(costs + 4 * cheapest, -1.0f);
    // the live neighbours, wrapping round (each search gives up after count steps)
    auto after = [&](uint32_t i) { return i + 1 < count ? i + 1 : 0u; };
    auto before = [&](uint32_t i) { return i != 0 ? i - 1 : count - 1; };
    uint32_t next = cheapest;
    for (uint32_t n = 0; n < count; ++n)
    {
        next = after(next);
        if (!dropped(cost(next)))
            break;
    }
    uint32_t next2 = next;
    for (uint32_t n = 0; n < count; ++n)
    {
        next2 = after(next2);
        if (!dropped(cost(next2)))
            break;
    }
    uint32_t prev = cheapest;
    for (uint32_t n = 0; n < count; ++n)
    {
        prev = before(prev);
        if (!dropped(cost(prev)))
            break;
    }
    uint32_t prev2 = prev;
    for (uint32_t n = 0; n < count; ++n)
    {
        prev2 = before(prev2);
        if (!dropped(cost(prev2)))
            break;
    }
    // cost of a corner: |(a - o) x (b - o)|^2 / (|b - o|^4 + 1), with a - o, b - o and the cross product on the stack
    auto corner = [&](uint32_t o, uint32_t a, uint32_t b, uint32_t crossAt, uint32_t aAt, uint32_t bAt) {
        const uint32_t po = points + 12 * o, pa = points + 12 * a, pb = points + 12 * b;
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(at(aAt + k), FPU_SUB_S(g.ldf(pa + k), g.ldf(po + k)));
        for (uint32_t k = 0; k < 12; k += 4)
            g.stf(at(bAt + k), FPU_SUB_S(g.ldf(pb + k), g.ldf(po + k)));
        const float ax = g.ldf(at(aAt)), ay = g.ldf(at(aAt + 4)), az = g.ldf(at(aAt + 8));
        const float bx = g.ldf(at(bAt)), by = g.ldf(at(bAt + 4)), bz = g.ldf(at(bAt + 8));
        const float cx = FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by));
        const float cy = FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz));
        const float cz = FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx));
        g.stf(at(crossAt + 8), cz);
        g.stf(at(crossAt), cx);
        g.stf(at(crossAt + 4), cy);
        const float bLen2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(bx, bx), FPU_MUL_S(by, by)), FPU_MUL_S(bz, bz));
        const float crossLen2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(cx, cx), FPU_MUL_S(cy, cy)), FPU_MUL_S(cz, cz));
        return FPU_DIV_S(crossLen2, FPU_ADD_S(FPU_MUL_S(bLen2, bLen2), 1.0f));
    };
    g.stf(costs + 4 * prev, corner(prev2, prev, next, 0, 0x10, 0x20));
    const float nextCost = corner(prev, next, next2, 0x30, 0x40, 0x50);
    g.stf(costs + 4 * next, nextCost);
    ctx->f[0] = nextCost;
    ret(ctx, 1);
}
