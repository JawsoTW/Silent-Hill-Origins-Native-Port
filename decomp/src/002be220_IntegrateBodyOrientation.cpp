// 0x2BE220 IntegrateBodyOrientation (world, i, dt f12): steps body i: with bit 0 of world+0x18[i] the spin about its fixed axis (world+0x50[i]) is
// applied by 0x2BDF78 and taken out of the angular velocity copy; 0x2BE0F8 turns the quaternion (world+0x10[i]) by that
// velocity (world+8[i] +0x10), the position (world+0[i] matrix +0x30) moves by the linear velocity * dt, and the matrix
// is rebuilt from the quaternion (scaled by 2 / |q|^2; +0xC set to 3) and passed to 0x24B650
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2BE220, IntegrateBodyOrientation, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t w = arg(ctx, 0), i = arg(ctx, 1);
    const float dt = ctx->f[12];
    const uint32_t sp = frame.at(0), spin = sp + 0x10;
    const uint32_t flags = g.ld32(g.ld32(w + 0x18) + i * 4);
    const uint32_t vel = g.ld32(w + 8) + i * 32, mat = g.ld32(w) + i * 64, quat = g.ld32(w + 0x10) + i * 16;
    g.stu64(spin, g.ldu64(vel + 0x10));
    g.st32(spin + 8, g.ld32(vel + 0x18));
    if (flags & 1)
    {
        const uint32_t axis = g.ld32(w + 0x50) + i * 16;
        float along = add_s(add_s(mul_s(g.ldf(spin), g.ldf(axis)), mul_s(g.ldf(spin + 4), g.ldf(axis + 4))), mul_s(g.ldf(spin + 8), g.ldf(axis + 8)));
        ctx->f[12] = mul_s(along, dt);
        jal(rdram, ctx, runtime, 0x2BDF78u, {quat, axis});
        along = neg_s(along);
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(spin + c, add_s(g.ldf(spin + c), mul_s(g.ldf(axis + c), along)));
    }
    ctx->f[12] = dt;
    jal(rdram, ctx, runtime, 0x2BE0F8u, {quat, spin});
    for (uint32_t c = 0; c < 12; c += 4)
        g.stf(sp + c, add_s(g.ldf(mat + 0x30 + c), mul_s(g.ldf(vel + c), dt)));
    // the rotation matrix of q = (x, y, z, w) scaled by s = 2 / |q|^2
    const auto q = [&](int k) { return g.ldf(quat + k * 4); };
    const float s = div_s(2.0f, add_s(mul_s(q(3), q(3)), add_s(add_s(mul_s(q(0), q(0)), mul_s(q(1), q(1))), mul_s(q(2), q(2)))));
    const float xs = mul_s(q(0), s), ys = mul_s(q(1), s), zs = mul_s(q(2), s);
    const float wx = mul_s(xs, q(3)), wy = mul_s(ys, q(3)), wz = mul_s(zs, q(3));
    const float xx = mul_s(q(0), xs), yy = mul_s(q(1), ys), zz = mul_s(q(2), zs);
    const float yz = mul_s(q(1), zs), xz = mul_s(q(2), xs), xy = mul_s(q(0), ys);
    g.stf(mat + 0x00, sub_s(1.0f, add_s(yy, zz)));
    g.stf(mat + 0x04, add_s(xy, wz));
    g.stf(mat + 0x08, sub_s(xz, wy));
    g.stf(mat + 0x10, sub_s(xy, wz));
    g.stf(mat + 0x14, sub_s(1.0f, add_s(zz, xx)));
    g.stf(mat + 0x18, add_s(yz, wx));
    g.stf(mat + 0x20, add_s(xz, wy));
    g.stf(mat + 0x24, sub_s(yz, wx));
    g.stf(mat + 0x28, sub_s(1.0f, add_s(xx, yy)));
    g.st32(mat + 0xC, 3);
    g.st32(mat + 0x30, 0);
    g.st32(mat + 0x34, 0);
    g.st32(mat + 0x38, 0);
    g.stu64(mat + 0x30, g.ldu64(sp));
    g.st32(mat + 0x38, g.ld32(sp + 8));
    jal(rdram, ctx, runtime, 0x24B650u, {mat});
    retVoid(ctx);
}
