// 0x2D3020 TriangleBounds(points, matrix, unused, box): the box of three points (+0, +0x10, +0x20), rotated by
// matrix (rows +0 / +0x10 / +0x20) and moved by its position (+0x30) into the frame first unless matrix is 0
// or points itself. For each axis the three values are ordered with three compares into a 5-bit code
// (0x10: p1 < p0, 8: p2 < p0, 4: p2 < p1); the 2-bit fields of 0x00321312 / 0x21312300 / 0x12300321 at that
// code give the largest / smallest / middle point, the largest going to box + 0 and the smallest to box +0x10.
// When the margin at points +0x4C is above 0 the box grows by it on every side. Returns box.
// No calls; leaves the registers as the game does (t0 the points used, t3 the pointer table, f0..f7 the last
// values). 0x90-byte frame: the moved points +0..+0x28 (the margin +0x30..+0x38), the rotated ones
// +0x40..+0x68, the last indices +0x70 / +0x74 / +0x78 and the table of the three points +0x80..+0x88.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2D3020, TriangleBounds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t pointsReg = reg64(ctx, 4), matrixReg = reg64(ctx, 5);
    const uint32_t points = static_cast<uint32_t>(pointsReg);
    const uint32_t matrix = static_cast<uint32_t>(matrixReg);
    const uint64_t boxReg = reg64(ctx, 7);
    const uint32_t box = static_cast<uint32_t>(boxReg);
    const uint32_t sp = reg(ctx, 29) - 0x90u;

    uint32_t p = points;
    uint64_t pReg = pointsReg;
    if (matrixReg != 0 && matrixReg != pointsReg)
    {
        for (uint32_t row = 0; row < 3u; ++row)
        {
            const float x = g.ldf(points + row * 0x10u), y = g.ldf(points + row * 0x10u + 4u);
            const float z = g.ldf(points + row * 0x10u + 8u);
            float v[3];
            for (uint32_t k = 0; k < 3u; ++k)
                v[k] = add_s(add_s(mul_s(x, g.ldf(matrix + k * 4u)), mul_s(y, g.ldf(matrix + 0x10u + k * 4u))),
                             mul_s(z, g.ldf(matrix + 0x20u + k * 4u)));
            for (uint32_t k = 0; k < 3u; ++k)
                g.stf(sp + 0x40u + row * 0x10u + k * 4u, v[k]);
            for (uint32_t k = 0; k < 3u; ++k)
                g.stf(sp + row * 0x10u + k * 4u, add_s(v[k], g.ldf(matrix + 0x30u + k * 4u)));
        }
        p = sp;
        pReg = sp;
    }
    const uint32_t table = sp + 0x80u;
    g.st32(table, p);
    g.st32(table + 4u, p + 0x10u);
    g.st32(table + 8u, p + 0x20u);
    const uint32_t kMax = 0x00321312u, kMin = 0x21312300u, kMid = 0x12300321u;

    float hi[3], lo[3];
    uint32_t maxIdx = 0, minIdx = 0, midIdx = 0;
    for (uint32_t k = 0; k < 3u; ++k)
    {
        const float a = g.ldf(p + k * 4u), b = g.ldf(p + 0x10u + k * 4u), c = g.ldf(p + 0x20u + k * 4u);
        uint32_t code = lt_s(b, a) ? 0x10u : 0u;
        if (lt_s(c, a))
            code |= 8u;
        if (lt_s(c, b))
            code |= 4u;
        minIdx = (kMin >> code) & 3u;
        maxIdx = (kMax >> code) & 3u;
        midIdx = (kMid >> code) & 3u;
        const uint32_t minPoint = g.ld32(table + minIdx * 4u), maxPoint = g.ld32(table + maxIdx * 4u);
        lo[k] = g.ldf(minPoint + k * 4u);
        if (k == 0)
        {
            g.st32(sp + 0x78u, maxIdx);
            g.stf(box + 0x10u, lo[k]);
            g.st32(sp + 0x74u, midIdx);
        }
        else
        {
            g.st32(sp + 0x74u, midIdx);
            g.stf(box + 0x10u + k * 4u, lo[k]);
            g.st32(sp + 0x78u, maxIdx);
        }
        hi[k] = g.ldf(maxPoint + k * 4u);
        g.st32(sp + 0x70u, minIdx);
        g.stf(box + k * 4u, hi[k]);
        if (k == 2u)
        {
            setReg(ctx, 6, minPoint);
            setReg(ctx, 4, table + maxIdx * 4u);
        }
    }

    // Registers as the game leaves them.
    setReg(ctx, 7, minIdx);
    setReg(ctx, 5, maxIdx);
    setReg(ctx, 3, midIdx);
    setReg64(ctx, 8, pReg);
    setReg64(ctx, 9, pointsReg);
    setReg(ctx, 10, kMid);
    setReg(ctx, 11, table);
    setReg(ctx, 12, kMax);
    setReg(ctx, 13, kMin);
    setReg64(ctx, 14, boxReg);
    setReg(ctx, 15, p + 0x10u);
    setReg(ctx, 24, p + 0x20u);
    ctx->f[7] = lo[0];
    ctx->f[6] = hi[0];
    ctx->f[5] = lo[1];
    ctx->f[2] = hi[1];
    ctx->f[4] = lo[2];
    ctx->f[1] = hi[2];
    const float margin = g.ldf(points + 0x4Cu);
    ctx->f[3] = margin;
    ctx->f[0] = 0.0f;
    if (lt_s(0.0f, margin))
    {
        g.stf(sp + 0x30u, margin);
        g.stf(sp + 0x34u, margin);
        g.stf(sp + 0x38u, margin);
        const float hx = add_s(hi[0], margin), hy = add_s(hi[1], margin);
        g.stf(box, hx);
        const float hz = add_s(hi[2], margin);
        g.stf(box + 4u, hy);
        g.stf(box + 8u, hz);
        const float lx = sub_s(lo[0], margin), lz = sub_s(lo[2], margin);
        g.stf(box + 0x10u, lx);
        const float ly = sub_s(lo[1], margin);
        g.stf(box + 0x18u, lz);
        g.stf(box + 0x14u, ly);
        ctx->f[0] = lx;
        ctx->f[2] = lz;
        ctx->f[1] = ly;
    }
    setReg64(ctx, 2, boxReg);
    retVoid(ctx);
}
