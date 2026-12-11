// 0x2C7A40 CollideConvexPair (pair, contact, margin f12): the two shapes (+0x50.. and +0xD0.. halves of the pair) are run through the
// distance query 0x2CCF40 (kinds 1 -> 0, 2 -> 1, else 2; result distance at stack+0x110 against radius sum +0x78 + +0xF8
// plus +0x110); when it hits within the margin the contact gets the pair's point (+0x100), ids, frictions (min of the
// two), the manifold from 0x2C6F90, zero impulses and the two materials (+0x6C/+0xEC) per point, and a normal override
// from a one-sided shape (+0x7C/+0xFC bit 0x40). Returns 1 for a contact, else 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2C7A40, CollideConvexPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x170);
    const uint32_t pair = arg(ctx, 0), contact = arg(ctx, 1);
    const float margin = ctx->f[12];
    const uint32_t sp = frame.at(0), work = sp + 0x10, dist = sp + 0x110, kindA = sp + 0x114, kindB = sp + 0x118;
    const float rA = g.ldf(pair + 0x78), rB = g.ldf(pair + 0xF8);
    const float radii = add_s(rA, rB);
    const uint32_t typeA = g.ld16(pair + 0x54), typeB = g.ld16(pair + 0xD4);
    const float gap = sub_s(rB, rA);
    g.stf(dist, add_s(g.ldf(pair + 0x110), radii));
    const auto kind = [](uint32_t t) { return t == 1 ? 0u : t == 2 ? 1u : 2u; };
    g.st32(kindA, kind(typeA));
    g.st32(kindB, kind(typeB));
    ctx->f[12] = gap;
    ctx->f[13] = g.ldf(pair + 0x10C);
    g.st32(sp, pair);
    g.st32(sp + 8, work);
    const uint32_t hit = jal(rdram, ctx, runtime, 0x2CCF40u,
        {g.ld32(pair + 0x50), typeA, g.ld32(pair + 0xD0), typeB, pair + 0x100, dist, kindA, kindB});
    ctx->f[0] = sub_s(g.ldf(dist), radii);
    ctx->f[12] = margin;
    if (lt_s(margin, ctx->f[0]) || hit == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint64_t point = g.ldu64(pair + 0x100);
    const uint32_t pointZ = g.ld32(pair + 0x108);
    g.stu64(contact, point);
    g.st32(contact + 8, pointZ);
    g.stu64(contact + 0xB4, g.ldu64(pair + 0x58));
    g.stu64(contact + 0xBC, g.ldu64(pair + 0xD8));
    ctx->f[13] = radii;
    const uint32_t a = g.ld8(kindA), b = g.ld8(kindB);
    const float frictionA = min_s(g.ldf(pair + 0x70), g.ldf(pair + 0xF0));
    g.st16(contact + 0xCE, 0);
    g.stf(contact + 0xC4, frictionA);
    g.st32(contact + 0xAC, 0);
    const float frictionB = min_s(g.ldf(pair + 0x74), g.ldf(pair + 0xF4));
    g.st8(contact + 0xCC, a);
    g.st8(contact + 0xCD, b);
    g.stf(contact + 0xC8, frictionB);
    jal(rdram, ctx, runtime, 0x2C6F90u, {pair, work, hit, contact});
    if (g.ld32(contact + 0xAC) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = 0.0f;
    for (uint32_t i = 0, p = contact + 0x20; i < g.ld32(contact + 0xAC); ++i, p += 0x28)
    {
        const uint32_t matA = g.ld32(pair + 0x6C);
        g.stf(p + 8, 0.0f);
        g.st32(p + 0xC, matA);
        g.stf(p + 4, 0.0f);
        const uint32_t matB = g.ld32(pair + 0xEC);
        g.stf(p, 0.0f);
        g.st32(p + 0x10, matB);
    }
    // a one-sided shape decides the normal: A's flipped, or B's as it is
    const auto oneSided = [&](uint32_t half, uint32_t kindAt) {
        const uint32_t sides = g.ld16(pair + half + 0x2E);
        if ((g.ld16(pair + half + 6) & ~sides) != 0)
            return true;
        return g.ld32(kindAt) == 2 && (sides & 1) != 0;
    };
    if ((g.ld16(pair + 0x7C) & 0x40) != 0 && g.ld16(pair + 0x7E) != 0xE)
    {
        if (oneSided(0x50, kindA))
        {
            ctx->f[0] = neg_s(g.ldf(pair + 0x60));
            g.stf(contact, ctx->f[0]);
            g.stf(contact + 4, neg_s(g.ldf(pair + 0x64)));
            ctx->f[0] = neg_s(g.ldf(pair + 0x68));
            g.stf(contact + 8, ctx->f[0]);
        }
    }
    else if ((g.ld16(pair + 0xFC) & 0x40) != 0 && g.ld16(pair + 0xFE) != 0xE)
    {
        if (oneSided(0xD0, kindB))
        {
            const uint64_t n = g.ldu64(pair + 0xE0);
            const uint32_t nz = g.ld32(pair + 0xE8);
            g.stu64(contact, n);
            g.st32(contact + 8, nz);
        }
    }
    ret(ctx, 1);
}
