// 0x251868 SlerpKeyframe(out, a, b, t in f12): blends two keyframes (rotation quaternion +8..+0x14, position
// +0x18..+0x20). The position is a + (b - a) * t. The quaternions: dot = a . b; when it is below 0 it is
// negated and so is b's quaternion (b is changed in place). From dot >= 0.99999 (0x3F7FBE77) on the blend is
// linear (1 - t, t); otherwise angle = acos(dot) and the weights are sin((1 - t) * angle) / sin(angle) and
// sin(t * angle) / sin(angle). acos and sin are the game's inlined float versions (newlib's acosf with its
// three ranges, |x| > 1 giving 0 or pi, and a sin polynomial with no range reduction), copied here op by op.
// Leaf.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

namespace
{
using namespace ps2x_decomp_fpu;

// acosf's rational approximation: p = z * (pS0 + z * (pS1 + ... + z * pS5)), q = 1 + z * (qS1 + ... + z * qS4).
float acosP(float z)
{
    float p = mul_s(z, fbits(0x3811EF08u));
    p = mul_s(z, add_s(p, fbits(0x3A4F7F04u)));
    p = mul_s(z, add_s(p, fbits(0xBD241146u)));
    p = mul_s(z, add_s(p, fbits(0x3E4E0AA8u)));
    p = mul_s(z, add_s(p, fbits(0xBEA6B090u)));
    return mul_s(z, add_s(p, fbits(0x3E2AAAABu)));
}
float acosQ(float z)
{
    float q = mul_s(z, fbits(0x3D9DC62Eu));
    q = mul_s(z, add_s(q, fbits(0xBF303361u)));
    q = mul_s(z, add_s(q, fbits(0x4001572Du)));
    q = mul_s(z, add_s(q, fbits(0xC019D139u)));
    return add_s(q, 1.0f);
}

// v0 gets what the inlined code leaves there: 1 (|x| > 1 or the polynomial for |x| < 0.5), 0 (tiny x),
// 0x23000000 (x <= -0.5) or the mask 0xFFFFF000 sign-extended (x >= 0.5).
float gameAcos(float x, uint64_t &v0)
{
    const uint32_t bits = std::bit_cast<uint32_t>(x);
    const uint32_t ix = bits & 0x7FFFFFFFu;
    v0 = 1;
    if (ix > 0x3F7FFFFFu)
        return static_cast<int32_t>(bits) > 0 ? 0.0f : fbits(0x40490FDBu);
    if (ix <= 0x3EFFFFFFu)
    {
        // |x| < 0.5
        if (ix <= 0x23000000u)
        {
            v0 = 0;
            return fbits(0x3FC90FDBu);
        }
        const float z = mul_s(x, x);
        const float r = div_s(acosP(z), acosQ(z));
        return sub_s(fbits(0x3FC90FDAu), sub_s(x, sub_s(fbits(0x33A22168u), mul_s(x, r))));
    }
    if (static_cast<int32_t>(bits) < 0)
    {
        // x <= -0.5
        v0 = 0x23000000u;
        const float z = mul_s(add_s(x, 1.0f), 0.5f);
        const float p = acosP(z);
        const float q = acosQ(z);
        const float s = sqrt_s(z);
        const float r = div_s(p, q);
        const float w = add_s(s, sub_s(mul_s(r, s), fbits(0x33A22168u)));
        return sub_s(fbits(0x40490FDAu), add_s(w, w));
    }
    // x >= 0.5
    v0 = 0xFFFFFFFFFFFFF000ull;
    const float z = mul_s(sub_s(1.0f, x), 0.5f);
    const float s = sqrt_s(z);
    const float df = fbits(std::bit_cast<uint32_t>(s) & 0xFFFFF000u);
    const float c = div_s(sub_s(z, mul_s(df, df)), add_s(s, df));
    const float r = div_s(acosP(z), acosQ(z));
    const float w = add_s(df, add_s(mul_s(r, s), c));
    return add_s(w, w);
}

// The inlined sin: x + z * x * (S1 + z * (S2 + ... + z * S6)), z = x * x.
float gameSin(float x)
{
    const float z = mul_s(x, x);
    const float v = mul_s(z, x);
    float r = mul_s(z, fbits(0x2F2EC9D3u));
    r = mul_s(z, add_s(r, fbits(0xB2D72F34u)));
    r = mul_s(z, add_s(r, fbits(0x3638EF1Bu)));
    r = mul_s(z, add_s(r, fbits(0xB9500D01u)));
    r = mul_s(z, add_s(r, fbits(0x3C088889u)));
    return add_s(x, mul_s(v, add_s(r, fbits(0xBE2AAAABu))));
}
}

PS2X_DECOMP(0x251868, SlerpKeyframe, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), b = reg(ctx, 6);
    const float t = ctx->f[12];

    float dot = add_s(add_s(add_s(mul_s(g.ldf(a + 8u), g.ldf(b + 8u)), mul_s(g.ldf(a + 0xCu), g.ldf(b + 0xCu))),
                            mul_s(g.ldf(a + 0x10u), g.ldf(b + 0x10u))),
                      mul_s(g.ldf(a + 0x14u), g.ldf(b + 0x14u)));
    for (uint32_t k = 0x18u; k <= 0x20u; k += 4u)
    {
        const float to = g.ldf(b + k), from = g.ldf(a + k);
        g.stf(out + k, add_s(from, mul_s(t, sub_s(to, from))));
    }
    if (lt_s(dot, 0.0f))
    {
        dot = neg_s(dot);
        const float x = neg_s(g.ldf(b + 8u)), y = neg_s(g.ldf(b + 0xCu)), z = neg_s(g.ldf(b + 0x10u));
        g.stf(b + 8u, x);
        g.stf(b + 0xCu, y);
        g.stf(b + 0x10u, z);
        g.stf(b + 0x14u, neg_s(g.ldf(b + 0x14u)));
    }
    float wa = sub_s(1.0f, t), wb = t;
    uint64_t v0 = 1;
    if (!le_s(fbits(0x3F7FBE77u), dot))
    {
        const float angle = gameAcos(dot, v0);
        const float inv = div_s(1.0f, gameSin(angle));
        wa = mul_s(gameSin(mul_s(wa, angle)), inv);
        wb = mul_s(gameSin(mul_s(wb, angle)), inv);
    }
    float last = 0.0f;
    for (uint32_t k = 8u; k <= 0x14u; k += 4u)
    {
        const float pa = mul_s(wa, g.ldf(a + k));
        last = mul_s(wb, g.ldf(b + k));
        g.stf(out + k, add_s(pa, last));
    }
    ctx->f[0] = last;
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
