// 0x2BA520 QuaternionProductHalfMatrix (p, q, pq, m): pq = the quaternion product of p and q (x, y, z, w), and m = a 3x4 block of the half pair products
// the solver uses with them (twelve floats, sums of four of the sixteen p[i] * q[j] each, halved); f0 is left as m +8
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2BA520, QuaternionProductHalfMatrix, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pa = arg(ctx, 0), qa = arg(ctx, 1), pq = arg(ctx, 2), m = arg(ctx, 3);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    float p[4], q[4];
    for (int i = 0; i < 4; ++i)
    {
        p[i] = ld(pa + 4 * i);
        q[i] = ld(qa + 4 * i);
    }
    float P[4][4]; // P[i][j] = p[i] * q[j]
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            P[i][j] = mul_s(p[i], q[j]);
    const float half = fbits(0x3F000000u);
    const float w0 = sub_s(add_s(sub_s(P[3][0], P[0][3]), P[2][1]), P[1][2]);
    const float w1 = add_s(add_s(sub_s(neg_s(P[1][3]), P[2][0]), P[3][1]), P[0][2]);
    const float w2 = add_s(sub_s(sub_s(P[1][0], P[2][3]), P[0][1]), P[3][2]);
    const float w3 = add_s(add_s(add_s(P[3][3], P[0][0]), P[1][1]), P[2][2]);
    const float m0 = mul_s(add_s(sub_s(sub_s(P[0][3], P[3][0]), P[1][2]), P[2][1]), half);
    const float m1 = mul_s(sub_s(add_s(sub_s(P[0][2], P[3][1]), P[1][3]), P[2][0]), half);
    const float m2 = mul_s(add_s(add_s(sub_s(neg_s(P[3][2]), P[0][1]), P[1][0]), P[2][3]), half);
    const float m3 = mul_s(sub_s(sub_s(add_s(P[3][3], P[0][0]), P[2][2]), P[1][1]), half);
    const float m4 = mul_s(add_s(add_s(add_s(P[0][1], P[3][2]), P[2][3]), P[1][0]), half);
    const float m5 = mul_s(sub_s(add_s(sub_s(P[0][2], P[3][1]), P[2][0]), P[1][3]), half);
    const float m6 = mul_s(add_s(sub_s(sub_s(P[1][0], P[2][3]), P[3][2]), P[0][1]), half);
    const float m7 = mul_s(sub_s(add_s(sub_s(P[1][1], P[2][2]), P[3][3]), P[0][0]), half);
    const float m8 = mul_s(add_s(add_s(add_s(P[1][2], P[2][1]), P[3][0]), P[0][3]), half);
    const float m9 = mul_s(add_s(add_s(add_s(P[2][0], P[1][3]), P[0][2]), P[3][1]), half);
    const float m10 = mul_s(sub_s(sub_s(add_s(P[1][2], P[2][1]), P[0][3]), P[3][0]), half);
    const float m11 = mul_s(add_s(sub_s(sub_s(P[2][2], P[1][1]), P[0][0]), P[3][3]), half);
    st(pq + 0xC, w3);
    st(pq + 4, w1);
    st(pq + 8, w2);
    st(pq, w0);
    st(m + 0x2C, m11);
    st(m, m0);
    st(m + 4, m1);
    st(m + 8, m2);
    st(m + 0xC, m3);
    st(m + 0x28, m10);
    const float rest[] = {m4, m5, m6, m7, m8, m9};
    for (uint32_t i = 0; i < 6; ++i)
        st(m + 0x10 + 4 * i, rest[i]);
    ctx->f[0] = m2;
    retVoid(ctx);
}
