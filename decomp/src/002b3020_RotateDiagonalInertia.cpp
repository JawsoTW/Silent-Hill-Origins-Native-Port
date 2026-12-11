// 0x2B3020 RotateDiagonalInertia (out, src): src is a diagonal inertia (+0, +4, +8) and a quaternion (+0xC..+0x18, xyz negated); out (3x3, rows of 0x10)
// = R diag R^T with R the quaternion's rotation matrix. src is re-read between stores like the game. Leaves v0 = 3 and f0 =
// src+0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B3020, RotateDiagonalInertia, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), src = arg(ctx, 1);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float w = ld(src + 0x18), x = neg_s(ld(src + 0xC)), y = neg_s(ld(src + 0x10)), z = neg_s(ld(src + 0x14));
    const float xx = mul_s(x, x), yy = mul_s(y, y), zz = mul_s(z, z);
    const float wz = mul_s(w, z), yz = mul_s(y, z), wx = mul_s(w, x), zx = mul_s(z, x), wy = mul_s(w, y), xy = mul_s(x, y);
    const auto twice = [](float v) { return add_s(v, v); };
    const float r00 = sub_s(1.0f, twice(add_s(yy, zz))), r01 = twice(add_s(xy, wz)), r02 = twice(sub_s(zx, wy));
    const float r10 = twice(sub_s(xy, wz)), r11 = sub_s(1.0f, twice(add_s(xx, zz))), r12 = twice(add_s(yz, wx));
    const float r20 = twice(add_s(zx, wy)), r21 = twice(sub_s(yz, wx)), r22 = sub_s(1.0f, twice(add_s(xx, yy)));
    // one entry: (a * d0 + b * d1) + c * d2 with the diagonal re-read
    const auto entry = [&](float a, float b, float c) { return add_s(add_s(mul_s(a, ld(src)), mul_s(b, ld(src + 4))), mul_s(c, ld(src + 8))); };
    st(out + 0, entry(mul_s(r00, r00), mul_s(r01, r01), mul_s(r02, r02)));
    const float m01 = entry(mul_s(r00, r10), mul_s(r01, r11), mul_s(r02, r12));
    st(out + 4, m01);
    const float m02 = entry(mul_s(r00, r20), mul_s(r01, r21), mul_s(r02, r22));
    st(out + 8, m02);
    st(out + 0x10, entry(mul_s(r10, r10), mul_s(r11, r11), mul_s(r12, r12)));
    const float m12 = entry(mul_s(r10, r20), mul_s(r11, r21), mul_s(r12, r22));
    st(out + 0x14, m12);
    ctx->f[0] = ld(src);
    const float m22a = mul_s(mul_s(r20, r20), ctx->f[0]), m22b = mul_s(mul_s(r21, r21), ld(src + 4)), m22c = mul_s(mul_s(r22, r22), ld(src + 8));
    st(out + 0x1C, m12);
    st(out + 0xC, m01);
    st(out + 0x18, m02);
    st(out + 0x20, add_s(add_s(m22a, m22b), m22c));
    ret(ctx, 3);
}
