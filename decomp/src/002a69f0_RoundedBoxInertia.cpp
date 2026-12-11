// 0x2A69F0 RoundedBoxInertia (box, inertia, offset): the unit-mass inertia of a box shape (half extents +0x40..+0x48) with rounded edges of
// radius +0x4C: without rounding (radius <= 0) the plain box terms times gp-0x7F5C; otherwise each axis sums the box,
// slab, edge-cylinder and corner-sphere terms (weights gp-0x7F70..-0x7F60) over the rounded volume. inertia+0..+8 = the
// axes, +0xC..+0x14 = 0, +0x18 = 1.0; offset+0..+8 = 0. Returns that volume in f0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A69F0, RoundedBoxInertia, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), out = arg(ctx, 1), offset = arg(ctx, 2);
    const float X = g.ldf(box + 0x40), Y = g.ldf(box + 0x44), Z = g.ldf(box + 0x48), R = g.ldf(box + 0x4C);
    const float xx = mul_s(X, X), yy = mul_s(Y, Y), zz = mul_s(Z, Z);
    const float sYZ = add_s(yy, zz), sZX = add_s(zz, xx), sXY = add_s(xx, yy);
    float volume = mul_s(mul_s(X, mul_s(Y, 8.0f)), Z);
    if (lt_s(0.0f, R))
    {
        const float wBox = g.ldf(0x6BB070u - 0x7F64u), wSlab = g.ldf(0x6BB070u - 0x7F60u);
        const float wEdge = g.ldf(0x6BB070u - 0x7F68u), wCorner = g.ldf(0x6BB070u - 0x7F6Cu), wCorner2 = g.ldf(0x6BB070u - 0x7F70u);
        const float rr = mul_s(R, R), r3 = mul_s(R, mul_s(R, 3.0f)), rEdge = mul_s(R, wEdge);
        const float halfRR = mul_s(rr, 0.5f), sphere = mul_s(add_s(rr, rr), wCorner2);
        // axis a with the other two b, c (cyclic: x -> y, z; y -> z, x; z -> x, y)
        const auto axis = [&](float a, float b, float c, float sBC) {
            const float bc = add_s(b, c), bc3 = mul_s(mul_s(bc, bc), bc);
            const float t1 = mul_s(mul_s(mul_s(mul_s(add_s(R, a), mul_s(b, 8.0f)), c), sBC), wBox);
            const float t2 = mul_s(mul_s(mul_s(add_s(mul_s(R, add_s(mul_s(R, bc), mul_s(b, mul_s(c, 6.0f)))), bc3), mul_s(R, 8.0f)), a), wBox);
            const float t3 = mul_s(mul_s(mul_s(add_s(mul_s(r3, bc), mul_s(bc3, 4.0f)), R), R), wSlab);
            const float t4 = mul_s(mul_s(mul_s(add_s(add_s(halfRR, sBC), add_s(halfRR, sBC)), a), rEdge), R);
            const float t5 = mul_s(mul_s(mul_s(mul_s(add_s(sphere, sBC), rEdge), R), R), wCorner);
            return add_s(add_s(add_s(add_s(t1, t2), t3), t4), t5);
        };
        const float ix = axis(X, Y, Z, sYZ), iy = axis(Y, Z, X, sZX), iz = axis(Z, X, Y, sXY);
        const float faces = mul_s(R, mul_s(add_s(add_s(mul_s(X, Y), mul_s(Y, Z)), mul_s(Z, X)), 8.0f));
        const float span = add_s(add_s(add_s(add_s(X, Y), Z), add_s(add_s(X, Y), Z)), mul_s(R, wCorner));
        volume = add_s(volume, add_s(faces, mul_s(mul_s(R, rEdge), span)));
        g.stf(out + 8, div_s(iz, volume));
        g.stf(out, div_s(ix, volume));
        g.stf(out + 4, div_s(iy, volume));
    }
    else
    {
        const float k = g.ldf(0x6BB070u - 0x7F5Cu);
        g.stf(out + 8, mul_s(sXY, k));
        g.stf(out, mul_s(sYZ, k));
        g.stf(out + 4, mul_s(sZX, k));
    }
    g.st32(out + 0xC, 0);
    g.stf(out + 0x18, 1.0f);
    g.st32(out + 0x10, 0);
    g.st32(out + 0x14, 0);
    const uint32_t zero = g.ld32(out + 0xC);
    g.st32(offset, zero);
    g.st32(offset + 8, zero);
    g.st32(offset + 4, zero);
    ctx->f[0] = volume;
    retVoid(ctx);
}
