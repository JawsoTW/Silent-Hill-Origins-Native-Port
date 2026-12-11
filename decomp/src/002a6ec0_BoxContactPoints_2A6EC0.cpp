// 0x2A6EC0 BoxContactPoints_2A6EC0(box, flip, n, out): the contact points of a box (half sizes box +0x40 /
// +0x44 / +0x48, its axes the unit ones: a local matrix at the stack's +0x40, whose +0x4C word gets bits 0x20003
// on top of what was there) pushed along n. Each axis with (n . axis)^2 > 0.25 steps to the n side (the count of
// steps to the minus side is kept as a parity); the others are flat. No flat axis: one point, out = n, out +0x54 =
// 1. One flat axis k: two points (the ends along k), out = (k x n) x k normalized by NormalizeOrUp (0x2B4830),
// +0x54 = 2. Two or more: four corners across the two other axes, the signs from the pair at 0x6B3A20 flipping in
// turn (which one first from flip xor (n . axis k > 0)), out = axis k * (1 - 2 * parity), +0x54 = 4. The points go
// to out +0x50 (set to out +0x10); out +0xC = point 0 . out. Returns out (f0 that dot).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2A6EC0, BoxContactPoints_2A6EC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), n = arg(ctx, 2), out = arg(ctx, 3);
    const uint64_t flip = reg64(ctx, 5);
    const Frame frame(ctx, 0xE0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    // on the stack: dots (n . axis) at +0, steps at +0x10, the centre at +0x20, half sizes at +0x30, the axes (a
    // matrix) at +0x40, a cross product at +0x80, the sign pair at +0x90; an axis number of -1 (three flat axes)
    // reads the word before, as in the game
    auto dotAt = [&](int32_t i) { return at(0x00) + static_cast<uint32_t>(4 * i); };
    auto stepAt = [&](int32_t i) { return at(0x10) + static_cast<uint32_t>(4 * i); };
    auto halfAt = [&](int32_t i) { return at(0x30) + static_cast<uint32_t>(4 * i); };
    auto axisAt = [&](int32_t i) { return at(0x40) + static_cast<uint32_t>(16 * i); };
    const uint32_t centre = at(0x20), cross = at(0x80), signs = at(0x90);
    const float one = 1.0f, zero = 0.0f;
    g.stf(at(0x40), one);
    g.st32(at(0x4C), g.ld32(at(0x4C)) | 0x20003u);
    g.stf(at(0x68), one);
    g.stf(at(0x54), one);
    for (uint32_t o : {0x50u, 0x48u, 0x44u, 0x64u, 0x60u, 0x58u, 0x78u, 0x74u, 0x70u})
        g.stf(at(o), zero);
    g.st32(out + 0x50, out + 0x10);
    const float nx = g.ldf(n), ny = g.ldf(n + 4), nz = g.ldf(n + 8);
    const float hx = g.ldf(box + 0x40), hy = g.ldf(box + 0x44), hz = g.ldf(box + 0x48);
    g.st64(centre, g.ldu64(at(0x70)));
    g.st32(centre + 8, g.ld32(at(0x78)));
    g.stf(halfAt(0), hx);
    g.stf(halfAt(1), hy);
    g.stf(halfAt(2), hz);

    int32_t flat = 0, k = 0;
    uint32_t parity = 0;
    for (int32_t i = 0; i < 3; ++i)
    {
        const uint32_t axis = axisAt(i);
        float d = FPU_ADD_S(FPU_MUL_S(nx, g.ldf(axis)), FPU_MUL_S(ny, g.ldf(axis + 4)));
        d = FPU_ADD_S(d, FPU_MUL_S(nz, g.ldf(axis + 8)));
        g.stf(dotAt(i), d);
        if (setCC(ctx, FPU_C_LT_S(0.25f, FPU_MUL_S(d, d))))
        {
            // a step of half the size, to the side n is on
            if (setCC(ctx, FPU_C_LT_S(zero, d)))
                g.stf(stepAt(i), g.ldf(halfAt(i)));
            else
            {
                parity ^= 1;
                g.stf(stepAt(i), FPU_NEG_S(g.ldf(halfAt(i))));
            }
            for (uint32_t c = 0; c < 12; c += 4)
                g.stf(centre + c, FPU_ADD_S(g.ldf(centre + c), FPU_MUL_S(g.ldf(axis + c), g.ldf(stepAt(i)))));
        }
        else
        {
            // a flat axis: k is the first one; with a second, the axis that isn't flat (3 - both)
            ++flat;
            g.st32(stepAt(i), 0);
            k = flat == 1 ? i : 3 - (i + k);
        }
    }

    const uint32_t points = g.ld32(out + 0x50);
    if (flat == 0)
    {
        // a corner: one point
        g.st64(out, g.ldu64(n));
        g.st32(out + 8, g.ld32(n + 8));
        g.st64(points, g.ldu64(centre));
        g.st32(points + 8, g.ld32(centre + 8));
        g.st16(out + 0x54, 1);
    }
    else if (flat == 1)
    {
        // an edge along axis k: its two ends, and out = (k x n) x k, normalized
        const uint32_t half = halfAt(k), axis = axisAt(k);
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(points + c, FPU_ADD_S(g.ldf(centre + c), FPU_MUL_S(g.ldf(axis + c), FPU_NEG_S(g.ldf(half)))));
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(points + 0x10 + c, FPU_ADD_S(g.ldf(centre + c), FPU_MUL_S(g.ldf(axis + c), g.ldf(half))));
        const float ax = g.ldf(axis), ay = g.ldf(axis + 4), az = g.ldf(axis + 8);
        const float mx = g.ldf(n), my = g.ldf(n + 4), mz = g.ldf(n + 8); // n again (the points may be on it)
        const float cx = FPU_SUB_S(FPU_MUL_S(ay, mz), FPU_MUL_S(az, my));
        g.stf(cross, cx);
        const float cy = FPU_SUB_S(FPU_MUL_S(az, mx), FPU_MUL_S(ax, mz));
        g.stf(cross + 4, cy);
        const float cz = FPU_SUB_S(FPU_MUL_S(ax, my), FPU_MUL_S(ay, mx));
        g.stf(cross + 8, cz);
        g.stf(out + 4, FPU_SUB_S(FPU_MUL_S(cz, ax), FPU_MUL_S(cx, az)));
        g.stf(out + 8, FPU_SUB_S(FPU_MUL_S(cx, ay), FPU_MUL_S(cy, ax)));
        g.stf(out + 0, FPU_SUB_S(FPU_MUL_S(cy, az), FPU_MUL_S(cz, ay)));
        call(rdram, ctx, runtime, 0x2B4830u, {out, out});
        g.st16(out + 0x54, 2);
    }
    else
    {
        // a face: four corners across the other two axes (u, then w), the signs flipping in turn
        g.st64(signs, g.ldu64(0x6B3A20u));
        const uint32_t u = (1u << (static_cast<uint32_t>(k) & 31)) & 3, w = (1u << u) & 3;
        const bool nSide = setCC(ctx, FPU_C_LT_S(zero, g.ldf(dotAt(k))));
        const float parityF = FPU_CVT_S_W(parity);
        uint32_t which = (flip ^ (nSide ? 1u : 0u)) != 0 ? 1u : 0u;
        const uint32_t axisU = axisAt(static_cast<int32_t>(u)), axisW = axisAt(static_cast<int32_t>(w));
        const uint32_t halfU = halfAt(static_cast<int32_t>(u)), halfW = halfAt(static_cast<int32_t>(w));
        uint32_t p = points;
        for (int corner = 0; corner < 4; ++corner)
        {
            float xyz[3];
            for (uint32_t c = 0; c < 3; ++c)
            {
                const float step = FPU_MUL_S(g.ldf(signs), g.ldf(halfU));
                xyz[c] = FPU_ADD_S(g.ldf(centre + 4 * c), FPU_MUL_S(g.ldf(axisU + 4 * c), step));
                g.stf(p + 4 * c, xyz[c]);
            }
            for (uint32_t c = 0; c < 3; ++c)
            {
                xyz[c] = FPU_ADD_S(xyz[c], FPU_MUL_S(g.ldf(axisW + 4 * c), FPU_MUL_S(g.ldf(signs + 4), g.ldf(halfW))));
                g.stf(p + 4 * c, xyz[c]);
            }
            g.stf(signs + 4 * which, FPU_NEG_S(g.ldf(signs + 4 * which)));
            which ^= 1;
            p += 0x10;
        }
        const float scale = FPU_SUB_S(one, FPU_ADD_S(parityF, parityF));
        const uint32_t axis = axisAt(k);
        g.stf(out + 8, FPU_MUL_S(g.ldf(axis + 8), scale));
        g.stf(out + 0, FPU_MUL_S(g.ldf(axis), scale));
        g.stf(out + 4, FPU_MUL_S(g.ldf(axis + 4), scale));
        g.st16(out + 0x54, 4);
    }
    // out +0xC: point 0 . out
    const uint32_t first = g.ld32(out + 0x50);
    float d = FPU_ADD_S(FPU_MUL_S(g.ldf(first), g.ldf(out)), FPU_MUL_S(g.ldf(first + 4), g.ldf(out + 4)));
    d = FPU_ADD_S(d, FPU_MUL_S(g.ldf(first + 8), g.ldf(out + 8)));
    g.stf(out + 0xC, d);
    ctx->f[0] = d;
    ret(ctx, out);
}
