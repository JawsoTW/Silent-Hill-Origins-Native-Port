// 0x2C6F90 AddClippedPath_2C6F90(planes, points, count, out, f12 offset, f13 bias): adds a polyline (points 16
// bytes apart) to out through AddPathPoint_2C6990. Each point's height is a = (r80 . p - r8C) / (r80 . r100) minus
// b = (r0 . p - rC) / (r0 . r100), with r0, r80, r100 the vectors at planes +0, +0x80, +0x100. One point is added
// with f12 = a - b - bias, f13 = 0, and AddPathPoint's v0 returned. For more, d = a - b - offset - bias goes on
// the stack; when even the lowest point has d > 0 nothing is added. Else the closed outline is clipped at d = 0
// (crossing points interpolated, d = 0) into a stack list of 12-byte points, and the length f13 = the summed x+y+z
// distances from the first point to each other one, times gp-0x7DF8 / (count - 1). With up to 4 points left each
// is added with f12 = d + offset; with more, each point's corner cost (the formula RemoveCheapestPoint_2C6AA0
// uses; the lowest point's is the constant at 0x6B3B3C) goes on the stack, RemoveCheapestPoint drops all but 4,
// and the 4 left are added. Returns 1 (also for count 0); f0 is left at the last value the game used.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2C6F90, AddClippedPath_2C6F90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t planes = arg(ctx, 0), points = arg(ctx, 1), count = arg(ctx, 2), out = arg(ctx, 3);
    const float offset = ctx->f[12], bias = ctx->f[13];
    const Frame frame(ctx, 0x2C0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    if (count == 0)
    {
        ret(ctx, 1);
        return;
    }
    auto dot = [&](uint32_t a, uint32_t b) {
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(a), g.ldf(b)), FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4))),
                         FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8)));
    };
    const float upper = dot(planes + 0x80, planes + 0x100), lower = dot(planes, planes + 0x100);
    auto height = [&](uint32_t p) {
        return FPU_SUB_S(FPU_DIV_S(FPU_SUB_S(dot(planes + 0x80, p), g.ldf(planes + 0x8C)), upper),
                         FPU_DIV_S(FPU_SUB_S(dot(planes, p), g.ldf(planes + 0xC)), lower));
    };
    if (count == 1)
    {
        ctx->f[12] = FPU_SUB_S(height(points), bias);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x2C6990u, {points, out});
        retVoid(ctx); // v0 is AddPathPoint's
        return;
    }
    // each point's d (stack +0), the lowest one, and the summed x+y+z distances from the first point
    const uint32_t dist = at(0x00), costs = at(0x40), clipDist = at(0x80), clipped = at(0xE0);
    float length = 0.0f;
    uint32_t lowest = 0;
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t p = points + 16 * i;
        const float d = FPU_SUB_S(FPU_SUB_S(height(p), offset), bias);
        g.stf(dist + 4 * i, d);
        if (i == 0)
            continue;
        if (setCC(ctx, FPU_C_LT_S(d, g.ldf(dist + 4 * lowest))))
            lowest = i;
        length = FPU_ADD_S(length, FPU_ADD_S(FPU_ADD_S(FPU_ABS_S(FPU_SUB_S(g.ldf(points), g.ldf(p))),
                                                       FPU_ABS_S(FPU_SUB_S(g.ldf(points + 4), g.ldf(p + 4)))),
                                             FPU_ABS_S(FPU_SUB_S(g.ldf(points + 8), g.ldf(p + 8)))));
    }
    float f0 = g.ldf(dist + 4 * lowest);
    if (setCC(ctx, FPU_C_LT_S(0.0f, f0)))
    {
        ctx->f[0] = f0;
        ret(ctx, 1);
        return;
    }
    // count - 1 as an unsigned number
    const uint32_t segments = count - 1;
    float segmentsF;
    if (static_cast<int32_t>(segments) >= 0)
        segmentsF = FPU_CVT_S_W(static_cast<int32_t>(segments));
    else
    {
        const float half = FPU_CVT_S_W(static_cast<int32_t>((segments >> 1) | (segments & 1)));
        segmentsF = FPU_ADD_S(half, half);
    }
    length = FPU_MUL_S(length, FPU_DIV_S(g.ldf(reg(ctx, 28) - 0x7DF8), segmentsF));
    // clip the closed outline at d = 0: the points with d <= 0 and the crossings, each with its d
    uint32_t kept = 0, lowestKept = 16;
    auto addCrossing = [&](uint32_t from, uint32_t to, float dFrom, float dTo) {
        const float t = FPU_DIV_S(dFrom, FPU_SUB_S(dFrom, dTo));
        const uint32_t q = points + 16 * from, p = points + 16 * to, c = clipped + 12 * kept;
        for (uint32_t k = 0; k < 12; k += 4)
        {
            f0 = FPU_MUL_S(t, FPU_SUB_S(g.ldf(p + k), g.ldf(q + k)));
            g.stf(c + k, FPU_ADD_S(g.ldf(q + k), f0));
        }
        g.stf(clipDist + 4 * kept, 0.0f);
        ++kept;
    };
    uint32_t prev = segments;
    for (uint32_t i = 0; i < count; ++i)
    {
        const float d = g.ldf(dist + 4 * i), dPrev = g.ldf(dist + 4 * prev);
        f0 = d;
        if (setCC(ctx, FPU_C_LE_S(d, 0.0f)))
        {
            if (setCC(ctx, FPU_C_LT_S(0.0f, dPrev)))
                addCrossing(prev, i, dPrev, d);
            const uint32_t p = points + 16 * i, c = clipped + 12 * kept;
            for (uint32_t k = 0; k < 12; k += 4)
                g.st32(c + k, g.ld32(p + k));
            if (i == lowest)
                lowestKept = kept;
            f0 = d;
            g.stf(clipDist + 4 * kept, d);
            ++kept;
        }
        else if (setCC(ctx, FPU_C_LE_S(dPrev, 0.0f)))
            addCrossing(prev, i, dPrev, d);
        prev = i;
    }
    ctx->f[0] = f0;
    setReg(ctx, 8, clipDist + 4 * kept);
    auto addPoint = [&](uint32_t i) {
        ctx->f[12] = FPU_ADD_S(g.ldf(clipDist + 4 * i), offset);
        ctx->f[13] = length;
        call(rdram, ctx, runtime, 0x2C6990u, {clipped + 12 * i, out});
    };
    if (kept <= 4)
    {
        for (uint32_t i = 0; i < kept; ++i)
            addPoint(i);
        ret(ctx, 1);
        return;
    }
    // each corner's cost, starting with the last point: |(c - p) x (n - p)|^2 / (|n - p|^4 + 1), with c - p, n - p
    // and the cross product on the stack
    setReg(ctx, 8, 12);
    const float lowestCost = g.ldf(0x6B3B3Cu);
    uint32_t before = kept - 2, corner = kept - 1;
    for (uint32_t next = 0; next < kept; ++next)
    {
        if (corner == lowestKept)
            g.stf(costs + 4 * corner, lowestCost);
        else
        {
            const uint32_t po = clipped + 12 * before, pa = clipped + 12 * corner, pb = clipped + 12 * next;
            for (uint32_t k = 0; k < 12; k += 4)
                g.stf(at(0x210 + k), FPU_SUB_S(g.ldf(pa + k), g.ldf(po + k)));
            for (uint32_t k = 0; k < 12; k += 4)
                g.stf(at(0x220 + k), FPU_SUB_S(g.ldf(pb + k), g.ldf(po + k)));
            const float ax = g.ldf(at(0x210)), ay = g.ldf(at(0x214)), az = g.ldf(at(0x218));
            const float bx = g.ldf(at(0x220)), by = g.ldf(at(0x224)), bz = g.ldf(at(0x228));
            const float cx = FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by));
            const float cy = FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz));
            const float cz = FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx));
            g.stf(at(0x208), cz);
            g.stf(at(0x200), cx);
            g.stf(at(0x204), cy);
            const float bLen2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(bx, bx), FPU_MUL_S(by, by)), FPU_MUL_S(bz, bz));
            const float crossLen2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(cx, cx), FPU_MUL_S(cy, cy)), FPU_MUL_S(cz, cz));
            g.stf(costs + 4 * corner, FPU_DIV_S(crossLen2, FPU_ADD_S(FPU_MUL_S(bLen2, bLen2), 1.0f)));
        }
        before = corner;
        corner = next;
    }
    for (uint32_t n = 4; n < kept; ++n)
        call(rdram, ctx, runtime, 0x2C6AA0u, {clipped, costs, kept});
    // add the points still live
    for (uint32_t i = 0; i < kept; ++i)
    {
        ctx->f[0] = g.ldf(costs + 4 * i);
        if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], -1.0f)))
            addPoint(i);
    }
    ret(ctx, 1);
}
