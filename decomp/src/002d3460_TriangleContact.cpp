// 0x2D3460 TriangleContact(tri, flip, dir, out): picks the part of the triangle tri (points +0 / +0x10 / +0x20,
// the plane normal +0x30) that faces the direction dir. Each point's -(dir . p) goes to the frame and is ordered
// into a 5-bit code as in 0x2D3020 (the fields of 0x00321312 / 0x21312300 / 0x12300321 give the largest /
// smallest / middle one; the indices go to +0x18 / +0x10 / +0x14).
// - dir . normal above (gp-0x7D74) or below (gp-0x7D70): the whole face. out gets the normal (negated when
//   dir . normal < 0), the list at out+0x50 = out+0x10 gets the three points (p0, p1, p2; or p0, p2, p1 when
//   flip is 0 and the normal was kept, or flip is not 0 and it was negated), out+0x54 = 3 and out+0x56 = 0.
// - otherwise the edge from the middle point to the smallest one, normalized (0x2B4830), when dir . edge is
//   under 0.5: out gets dir - edge * (dir . edge), normalized, the list the two points (out+0x54 = 2) and
//   out+0x56 the halfword at 0x6AEC80 + 2 * the largest index. Else only the smallest point (out+0x54 = 1),
//   out gets dir and out+0x56 the halfword at 0x6AEC86 + 2 * the smallest index.
// Then out+0xC = dir . (the smallest point) and out is returned.
// 0x70-byte frame: the table of the three points +0..+8, the indices +0x10..+0x18, the projections
// +0x20..+0x28, the edge +0x30..+0x38, ra +0x40, s1 +0x50, s0 +0x60.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

namespace
{
void copy12(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint64_t xy = g.ld64(from);
    const uint32_t z = g.ld32(from + 8u);
    g.st64(to, xy);
    g.st32(to + 8u, z);
}
}

PS2X_DECOMP(0x2D3460, TriangleContact, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t triReg = reg64(ctx, 4);
    const uint32_t tri = static_cast<uint32_t>(triReg);
    const uint64_t flip = reg64(ctx, 5);
    const uint32_t dir = reg(ctx, 6);
    const uint64_t outReg = reg64(ctx, 7);
    const uint32_t out = static_cast<uint32_t>(outReg);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x70);
    const uint32_t sp = f.at(0);
    uint64_t saved[4]; // s0-s1
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x60u, saved[0]);
    g.st64(sp + 0x68u, saved[1]);
    g.st64(sp + 0x50u, saved[2]);
    g.st64(sp + 0x58u, saved[3]);
    g.st64(sp + 0x40u, reg64(ctx, 31));
    setReg(ctx, 17, dir);
    setReg64(ctx, 16, outReg);

    const float dx = g.ldf(dir), dy = g.ldf(dir + 4u), dz = g.ldf(dir + 8u);
    float proj[3];
    for (uint32_t i = 0; i < 3u; ++i)
    {
        const uint32_t pt = tri + i * 0x10u;
        proj[i] = add_s(add_s(mul_s(dx, g.ldf(pt)), mul_s(dy, g.ldf(pt + 4u))), mul_s(dz, g.ldf(pt + 8u)));
    }
    const float nx = g.ldf(tri + 0x30u), ny = g.ldf(tri + 0x34u), nz = g.ldf(tri + 0x38u);
    ctx->f[12] = nz;
    g.st32(sp + 8u, tri + 0x20u);
    g.st32(sp, tri);
    g.st32(sp + 4u, tri + 0x10u);
    const float facing = add_s(add_s(mul_s(dx, nx), mul_s(dy, ny)), mul_s(dz, nz));
    for (uint32_t i = 0; i < 3u; ++i)
    {
        proj[i] = neg_s(proj[i]);
        g.stf(sp + 0x20u + i * 4u, proj[i]);
    }
    uint32_t code = lt_s(proj[1], proj[0]) ? 0x10u : 0u;
    if (lt_s(proj[2], proj[0]))
        code |= 8u;
    if (lt_s(proj[2], proj[1]))
        code |= 4u;
    const uint32_t maxIdx = (0x00321312u >> code) & 3u;
    const uint32_t minIdx = (0x21312300u >> code) & 3u;
    const uint32_t midIdx = (0x12300321u >> code) & 3u;
    g.st32(sp + 0x18u, maxIdx);
    g.st32(sp + 0x14u, midIdx);
    g.st32(sp + 0x10u, minIdx);

    if (lt_s(g.ldf(gp - 0x7D74u), facing) || lt_s(facing, g.ldf(gp - 0x7D70u)))
    {
        // The whole face.
        copy12(g, out, tri + 0x30u);
        g.st32(out + 0x50u, out + 0x10u);
        // The winding is reversed when exactly one of "flip" and "facing away" holds (the game only tests
        // flip == 0 after negating the normal; otherwise it branches on flip itself).
        const bool away = lt_s(facing, 0.0f);
        const bool reversed = away ? flip != 0 : flip == 0;
        if (away)
        {
            const float x = neg_s(g.ldf(out)), y = neg_s(g.ldf(out + 4u)), z = neg_s(g.ldf(out + 8u));
            g.stf(out, x);
            g.stf(out + 4u, y);
            g.stf(out + 8u, z);
        }
        const uint32_t order[2][3] = {{0u, 4u, 8u}, {0u, 8u, 4u}};
        const uint32_t *o = order[reversed ? 1 : 0];
        for (uint32_t i = 0; i < 3u; ++i)
            copy12(g, g.ld32(out + 0x50u) + i * 0x10u, g.ld32(sp + o[i]));
        g.st16(out + 0x56u, 0);
        g.st16(out + 0x54u, 3);
    }
    else
    {
        const uint32_t a = g.ld32(sp + minIdx * 4u), b = g.ld32(sp + midIdx * 4u);
        g.stf(sp + 0x30u, sub_s(g.ldf(a), g.ldf(b)));
        g.stf(sp + 0x34u, sub_s(g.ldf(a + 4u), g.ldf(b + 4u)));
        g.stf(sp + 0x38u, sub_s(g.ldf(a + 8u), g.ldf(b + 8u)));
        setReg(ctx, 4, sp + 0x30u);
        setReg(ctx, 5, sp + 0x30u);
        setReg(ctx, 6, code);
        setReg64(ctx, 8, triReg);
        call(rdram, ctx, runtime, 0x2B4830u);
        const float ex = g.ldf(sp + 0x30u), ey = g.ldf(sp + 0x34u), ez = g.ldf(sp + 0x38u);
        float along = add_s(add_s(mul_s(g.ldf(dir), ex), mul_s(g.ldf(dir + 4u), ey)), mul_s(g.ldf(dir + 8u), ez));
        if (lt_s(along, 0.5f))
        {
            // The edge: dir with its part along the edge taken out.
            g.st32(out + 0x50u, out + 0x10u);
            const uint32_t pMin = g.ld32(sp + g.ld32(sp + 0x10u) * 4u);
            const uint32_t pMid = g.ld32(sp + g.ld32(sp + 0x14u) * 4u);
            const uint32_t minZ = g.ld32(pMin + 8u);
            copy12(g, out + 0x10u, pMin);
            const uint32_t midZ = g.ld32(pMid + 8u);
            copy12(g, g.ld32(out + 0x50u) + 0x10u, pMid);
            g.st16(out + 0x54u, 2);
            along = neg_s(along);
            const float ox = add_s(g.ldf(dir), mul_s(g.ldf(sp + 0x30u), along));
            const float ey2 = mul_s(g.ldf(sp + 0x34u), along), ez2 = mul_s(g.ldf(sp + 0x38u), along);
            g.stf(out, ox);
            g.stf(out + 4u, add_s(g.ldf(dir + 4u), ey2));
            g.stf(out + 8u, add_s(g.ldf(dir + 8u), ez2));
            setReg64(ctx, 4, outReg);
            setReg64(ctx, 5, outReg);
            setReg(ctx, 6, 2);
            setReg(ctx, 7, midZ);
            setReg(ctx, 8, minZ);
            call(rdram, ctx, runtime, 0x2B4830u);
            g.st16(out + 0x56u, g.ld16(0x6AEC80u + g.ld32(sp + 0x18u) * 2u));
        }
        else
        {
            // Only the smallest point.
            g.st32(out + 0x50u, out + 0x10u);
            const uint32_t idx = g.ld32(sp + 0x10u);
            const uint32_t pMin = g.ld32(sp + idx * 4u);
            copy12(g, out + 0x10u, pMin);
            const uint16_t tag = g.ld16(0x6AEC80u + (idx + 3u) * 2u);
            g.st16(out + 0x54u, 1);
            copy12(g, out, dir);
            g.st16(out + 0x56u, tag);
        }
    }
    ctx->f[0] = neg_s(g.ldf(sp + 0x20u + g.ld32(sp + 0x10u) * 4u));
    g.stf(out + 0xCu, ctx->f[0]);
    setReg64(ctx, 2, outReg);
    saved[0] = g.ld64(sp + 0x60u);
    saved[1] = g.ld64(sp + 0x68u);
    saved[2] = g.ld64(sp + 0x50u);
    saved[3] = g.ld64(sp + 0x58u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x40u));
    retVoid(ctx);
}
