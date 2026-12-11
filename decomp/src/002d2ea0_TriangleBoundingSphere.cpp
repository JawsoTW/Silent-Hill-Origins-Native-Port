// 0x2D2EA0 TriangleBoundingSphere(triangle, sphere): a sphere around a triangle (corners +0, +0x10, +0x20; a margin
// at +0x4C). The centre (sphere +0..+8) is the corners' sum times gp-0x7D78 (1/3); the radius (+0xC) is the
// distance to the furthest corner plus the margin. Returns the sphere. The game finds the furthest corner by
// comparing the negated squared distances (kept on its 0x10-byte frame; a tie keeps the earlier corner) and picks
// it with the lookup 0x21312300 >> bits & 3 (NaNs can make that 3, the frame word after them), then sqrt.s.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2D2EA0, TriangleBoundingSphere, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tri = reg(ctx, 4), sphere = reg(ctx, 5);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    // the sum, stored as it goes (x and y twice)
    float x = add_s(g.ldf(tri), g.ldf(tri + 0x10u));
    g.stf(sphere, x);
    float y = add_s(g.ldf(tri + 4u), g.ldf(tri + 0x14u));
    g.stf(sphere + 4u, y);
    float z = add_s(g.ldf(tri + 8u), g.ldf(tri + 0x18u));
    g.stf(sphere + 8u, z);
    x = add_s(x, g.ldf(tri + 0x20u));
    g.stf(sphere, x);
    y = add_s(y, g.ldf(tri + 0x24u));
    g.stf(sphere + 4u, y);
    z = add_s(z, g.ldf(tri + 0x28u));
    const float third = g.ldf(gp - 0x7D78u);
    z = mul_s(z, third);
    x = mul_s(x, third);
    y = mul_s(y, third);
    g.stf(sphere + 8u, z);
    g.stf(sphere, x);
    g.stf(sphere + 4u, y);
    float negDist[3];
    for (uint32_t c = 0; c < 3; ++c)
    {
        const uint32_t corner = tri + c * 0x10u;
        const float dx = sub_s(x, g.ldf(corner)), dy = sub_s(y, g.ldf(corner + 4u)), dz = sub_s(z, g.ldf(corner + 8u));
        negDist[c] = neg_s(add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz)));
        g.stf(sp + c * 4u, negDist[c]);
    }
    uint32_t bits = 0;
    if (lt_s(negDist[1], negDist[0]))
        bits = 0x10;
    if (lt_s(negDist[2], negDist[0]))
        bits |= 8;
    if (lt_s(negDist[2], negDist[1]))
        bits |= 4;
    const uint32_t furthest = static_cast<uint32_t>(static_cast<int32_t>(0x21312300) >> bits) & 3u;
    setReg(ctx, 3, sp + furthest * 4u); // v1
    ctx->f[0] = add_s(sqrt_s(neg_s(g.ldf(sp + furthest * 4u))), g.ldf(tri + 0x4Cu));
    g.stf(sphere + 0xCu, ctx->f[0]);
    setReg(ctx, 2, sphere);
    retVoid(ctx);
}
