// 0x1E2D20 SlerpKeys(out, a, b, t in f12): spherical blend of a's and b's quaternions (+8..+0x14) into out. When
// their dot product is negative, b's quaternion is negated in place (and the dot). Below a dot of 0.999 the weights
// are sin((1-t)θ)/sinθ and sin(tθ)/sinθ with θ = acos(dot) (0x26CC80 acos, 0x26C590 sin), else 1-t and t. The six
// floats at +0x18..+0x2C are then blended as a + w * (b - a) using the second weight, as the original does (so not
// with t itself when the slerp path ran). f0 = the last w * (b - a).
// 0x60-byte frame: return address at +0, s2 +0x10, s1 +0x20, s0 +0x30, f20 +0x40, f21 +0x48, f22 +0x50, f23 +0x58.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E2D20, SlerpKeys, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float t = ctx->f[12];
    Frame f(ctx, 0x60);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.stf(f.at(0x50), ctx->f[22]);
    g.st64(f.at(0), reg64(ctx, 31));
    g.stf(f.at(0x58), ctx->f[23]);
    g.stf(f.at(0x48), ctx->f[21]);
    g.stf(f.at(0x40), ctx->f[20]);
    setReg64(ctx, 16, b);
    setReg64(ctx, 17, a);
    setReg64(ctx, 18, out);

    const float bx = g.ldf(b + 8u), by = g.ldf(b + 0xCu);
    float dot = add_s(mul_s(g.ldf(a + 8u), bx), mul_s(g.ldf(a + 0xCu), by));
    const float bz = g.ldf(b + 0x10u);
    dot = add_s(dot, mul_s(g.ldf(a + 0x10u), bz));
    const float bw = g.ldf(b + 0x14u);
    dot = add_s(dot, mul_s(g.ldf(a + 0x14u), bw));
    if (lt_s(dot, 0.0f))
    {
        dot = neg_s(dot);
        g.stf(b + 8u, neg_s(bx));
        g.stf(b + 0xCu, neg_s(by));
        g.stf(b + 0x10u, neg_s(bz));
        g.stf(b + 0x14u, neg_s(bw));
    }
    const float one = fbits(0x3F800000u);
    float wa = sub_s(one, t), wb = t;
    if (lt_s(dot, fbits(0x3F7FBE77u)))
    {
        ctx->f[12] = dot;
        call(rdram, ctx, runtime, 0x26CC80u);
        const float theta = ctx->f[0];
        ctx->f[12] = theta;
        call(rdram, ctx, runtime, 0x26C590u);
        const float inv = div_s(one, ctx->f[0]);
        ctx->f[12] = mul_s(wa, theta);
        call(rdram, ctx, runtime, 0x26C590u);
        ctx->f[12] = mul_s(t, theta);
        wa = mul_s(inv, ctx->f[0]);
        call(rdram, ctx, runtime, 0x26C590u);
        wb = mul_s(inv, ctx->f[0]);
    }
    for (uint32_t o = 8u; o <= 0x14u; o += 4u)
    {
        const float va = g.ldf(a + o), vb = g.ldf(b + o);
        g.stf(out + o, add_s(mul_s(wa, va), mul_s(wb, vb)));
    }
    float last = 0.0f;
    for (uint32_t o = 0x18u; o <= 0x2Cu; o += 4u)
    {
        // the loads go a-then-b at +0x1C, +0x20, +0x28 and +0x2C, b-then-a at +0x18 and +0x24
        float va, vb;
        if (o == 0x18u || o == 0x24u)
        {
            vb = g.ldf(b + o);
            va = g.ldf(a + o);
        }
        else
        {
            va = g.ldf(a + o);
            vb = g.ldf(b + o);
        }
        last = mul_s(wb, sub_s(vb, va));
        g.stf(out + o, add_s(va, last));
    }
    ctx->f[0] = last;
    std::memcpy(&ctx->r[16], s, sizeof s);
    ctx->f[23] = g.ldf(f.at(0x58));
    ctx->f[21] = g.ldf(f.at(0x48));
    ctx->f[20] = g.ldf(f.at(0x40));
    ctx->f[22] = g.ldf(f.at(0x50));
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    retVoid(ctx);
}
