// 0x251120 MatrixFromQuatPos(matrix, key): the 3x4 matrix of a keyframe: the rotation of the quaternion (x, y, z, w)
// at key+8..+0x14 (rows: 1 - 2(yy + zz), 2(xy + wz), 2(zx - wy); 2(xy - wz), 1 - 2(xx + zz), 2(yz + wx); 2(zx + wy),
// 2(yz - wx), 1 - 2(xx + yy)), flags +0xC = 3 (also returned) and the position key+0x18..+0x20 at +0x30. The products are kept on the
// frame as the game does; f0 is the position's z.
// 0x30-byte frame (no calls, no ra). Reached only through a pointer.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x251120, MatrixFromQuatPos, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = reg(ctx, 4), key = reg(ctx, 5);
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    const float x = g.ldf(key + 8u), y = g.ldf(key + 0xCu), z = g.ldf(key + 0x10u), w = g.ldf(key + 0x14u);
    const float xx = mul_s(x, x), yy = mul_s(y, y), zz = mul_s(z, z);
    const float wz = mul_s(w, z), yz = mul_s(y, z), wx = mul_s(w, x), zx = mul_s(z, x), wy = mul_s(w, y), xy = mul_s(x, y);
    g.st32(m + 0xCu, 3);
    g.st32(m + 0x30u, 0);
    g.st32(m + 0x34u, 0);
    g.st32(m + 0x38u, 0);
    g.stf(sp + 4u, yy);
    g.stf(sp, xx);
    g.stf(sp + 8u, zz);
    g.stf(sp + 0x10u, yz);
    g.stf(sp + 0x14u, zx);
    g.stf(sp + 0x20u, wx);
    g.stf(sp + 0x18u, xy);
    g.stf(sp + 0x24u, wy);
    g.stf(sp + 0x28u, wz);
    const auto twice = [](float v) { return add_s(v, v); };
    g.stf(m + 0x28u, sub_s(1.0f, twice(add_s(xx, yy))));
    g.stf(m, sub_s(1.0f, twice(add_s(yy, zz))));
    g.stf(m + 4u, twice(add_s(xy, wz)));
    g.stf(m + 8u, twice(sub_s(zx, wy)));
    g.stf(m + 0x10u, twice(sub_s(xy, wz)));
    g.stf(m + 0x14u, sub_s(1.0f, twice(add_s(xx, zz))));
    g.stf(m + 0x18u, twice(add_s(yz, wx)));
    g.stf(m + 0x20u, twice(add_s(zx, wy)));
    g.stf(m + 0x24u, twice(sub_s(yz, wx)));
    for (uint32_t c = 0; c < 3; ++c)
        g.st32(m + 0x30u + c * 4u, g.ld32(key + 0x18u + c * 4u));
    ctx->f[0] = g.ldf(m + 0x38u);
    ret(ctx, 3); // v0 still holds the flags word
}
