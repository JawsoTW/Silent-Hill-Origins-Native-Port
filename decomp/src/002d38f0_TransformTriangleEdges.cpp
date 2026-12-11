// 0x2D38F0 TransformTriangleEdges(points, matrix, out, edges): points is three points (+0, +0x10, +0x20) and a
// fourth one at +0x30, with a size at +0x1C. When matrix is 0 or points itself the points are used as they are;
// otherwise each is rotated by matrix (rows +0 / +0x10 / +0x20) into the frame at +0x40.. and the first three are
// also moved by its position (+0x30) into the frame at +0.. (the fourth is only rotated, at +0x30).
// out gets the fourth point (12 bytes) and the size twice (+0xC, +0x10). edges gets p1 - p0, p2 - p0 and
// p2 - p1, each normalized in place by 0x2B4830. Returns 1.
// 0x90-byte frame: the points +0..+0x3B, the rotated ones +0x40..+0x6B, ra +0x70, s0 +0x80.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2D38F0, TransformTriangleEdges, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t points = reg(ctx, 4);
    uint32_t matrix = reg(ctx, 5);
    const uint32_t out = reg(ctx, 6);
    const uint64_t edgesReg = reg64(ctx, 7);
    const uint32_t edges = static_cast<uint32_t>(edgesReg);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[2]; // s0
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x80u, saved[0]);
    g.st64(sp + 0x88u, saved[1]);
    g.st64(sp + 0x70u, reg64(ctx, 31));
    setReg64(ctx, 16, edgesReg);

    if (matrix == points || matrix == 0)
    {
        matrix = points;
    }
    else
    {
        for (uint32_t row = 0; row < 4u; ++row)
        {
            const float x = g.ldf(points + row * 0x10u), y = g.ldf(points + row * 0x10u + 4u);
            const float z = g.ldf(points + row * 0x10u + 8u);
            float v[3];
            for (uint32_t k = 0; k < 3u; ++k)
                v[k] = add_s(add_s(mul_s(x, g.ldf(matrix + k * 4u)), mul_s(y, g.ldf(matrix + 0x10u + k * 4u))),
                             mul_s(z, g.ldf(matrix + 0x20u + k * 4u)));
            if (row < 3u)
            {
                for (uint32_t k = 0; k < 3u; ++k)
                    g.stf(sp + 0x40u + row * 0x10u + k * 4u, v[k]);
                for (uint32_t k = 0; k < 3u; ++k)
                    g.stf(sp + row * 0x10u + k * 4u, add_s(v[k], g.ldf(matrix + 0x30u + k * 4u)));
            }
            else
            {
                for (uint32_t k = 0; k < 3u; ++k)
                    g.stf(sp + 0x30u + k * 4u, v[k]);
            }
        }
        matrix = sp;
    }

    // out: the fourth point, then the size twice.
    const uint64_t xy = g.ld64(matrix + 0x30u);
    const uint32_t z = g.ld32(matrix + 0x38u);
    g.st64(out, xy);
    g.st32(out + 8u, z);
    const uint32_t size = g.ld32(points + 0x1Cu);
    g.st32(out + 0xCu, size);
    g.st32(out + 0x10u, size);

    // edges: p1 - p0, p2 - p0, p2 - p1.
    const uint32_t pairs[3][2] = {{0x10u, 0u}, {0x20u, 0u}, {0x20u, 0x10u}};
    for (uint32_t e = 0; e < 3u; ++e)
        for (uint32_t k = 0; k < 3u; ++k)
            g.stf(edges + e * 0xCu + k * 4u,
                  sub_s(g.ldf(matrix + pairs[e][0] + k * 4u), g.ldf(matrix + pairs[e][1] + k * 4u)));
    for (uint32_t e = 0; e < 3u; ++e)
    {
        setReg(ctx, 4, edges + e * 0xCu);
        setReg(ctx, 5, edges + e * 0xCu);
        call(rdram, ctx, runtime, 0x2B4830u);
    }
    saved[0] = g.ld64(sp + 0x80u);
    saved[1] = g.ld64(sp + 0x88u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x70u));
    ret(ctx, 1);
}
