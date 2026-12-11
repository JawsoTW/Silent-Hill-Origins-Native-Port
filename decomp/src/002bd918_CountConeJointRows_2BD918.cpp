// 0x2BD918 CountConeJointRows_2BD918(joint, maxOnly): counts the solver rows a joint with linear, twist and
// swing limits needs. Its description (joint +0x4C) has two flag words, +0x40 (the "upper" side, state 2) and
// +0x54 (the "lower" side, state 1): bits 0x38 linear, bit 0 twist, bits 6 swing. With neither set it returns 0.
// With maxOnly it returns the count the flags allow (one row per kind). Otherwise both bodies' frames are fetched
// (GetJointBodyFrame_2BA138 on joint +0x50 / +0x58), their relative quaternion
// (QuaternionProductHalfMatrix_2BA520) is turned into a matrix on the stack, and each kind adds a row when its
// limit is passed: linear when the distance between the anchors (NormalizeOrUp_2B4830) is beyond +0x44 / +0x58,
// twist when (1 - c^2) w^2 < c^2 x^2 for the cosine c at +0x48 / +0x5C, swing when the matrix's +0x10 / +0x20
// terms, scaled by the limits +0x4C/+0x50 / +0x60/+0x64 (capped by a constant), exceed (2s(s + 1))^2 with s = |(x,
// w)|. v0 is the count; f0 is left at the last value the game computed.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2BD918, CountConeJointRows_2BD918, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t joint = arg(ctx, 0);
    const Frame frame(ctx, 0x1C0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    const uint32_t desc = g.ld32(joint + 0x4C);
    if (g.ld32(desc + 0x40) == 0 && g.ld32(desc + 0x54) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (arg(ctx, 1) != 0)
    {
        const uint32_t flags = g.ld32(g.ld32(joint + 0x4C) + 0x40) | g.ld32(g.ld32(joint + 0x4C) + 0x54);
        const uint32_t rows = ((flags & 0x38) != 0) + (flags & 1);
        ret(ctx, (flags & 6) ? rows + 1 : rows);
        return;
    }
    // the two bodies' frames: rotations at +0xE0/+0xF0, anchors in the matrices at +0x20/+0x60 (+0x30)
    call(rdram, ctx, runtime, 0x2BA138u, {joint + 0x50, desc + 4, at(0xE0), at(0x170), at(0x20)});
    call(rdram, ctx, runtime, 0x2BA138u, {joint + 0x58, g.ld32(joint + 0x4C) + 0x20, at(0xF0), at(0x174), at(0x60)});
    for (uint32_t o = 0; o < 12; o += 4) // the offset between the anchors
        g.stf(at(o), FPU_SUB_S(g.ldf(at(0x50 + o)), g.ldf(at(0x90 + o))));
    call(rdram, ctx, runtime, 0x2BA520u, {at(0xE0), at(0xF0), at(0x130), at(0x100)});
    // the relative quaternion as a rotation matrix (rows at +0xA0, +0xB0, +0xC0; +0xAC = 3, +0xD0 = 0)
    const float x = g.ldf(at(0x130)), y = g.ldf(at(0x134)), z = g.ldf(at(0x138)), w = g.ldf(at(0x13C));
    const float xx = FPU_MUL_S(x, x), yy = FPU_MUL_S(y, y), zz = FPU_MUL_S(z, z);
    const float wz = FPU_MUL_S(w, z), yz = FPU_MUL_S(y, z), wx = FPU_MUL_S(w, x), zx = FPU_MUL_S(z, x);
    const float wy = FPU_MUL_S(w, y), xy = FPU_MUL_S(x, y);
    g.stf(at(0x140), xx);
    g.stf(at(0x144), yy);
    g.stf(at(0x148), zz);
    g.stf(at(0x150), yz);
    g.stf(at(0x154), zx);
    g.stf(at(0x158), xy);
    g.stf(at(0x160), wx);
    g.stf(at(0x164), wy);
    g.stf(at(0x168), wz);
    auto twice = [](float v) { return FPU_ADD_S(v, v); };
    g.stf(at(0xA0), FPU_SUB_S(1.0f, twice(FPU_ADD_S(yy, zz))));
    g.stf(at(0xA4), twice(FPU_ADD_S(xy, wz)));
    g.stf(at(0xA8), twice(FPU_SUB_S(zx, wy)));
    g.st32(at(0xAC), 3);
    const float m10 = twice(FPU_SUB_S(xy, wz));
    g.stf(at(0xB0), m10);
    g.stf(at(0xB4), FPU_SUB_S(1.0f, twice(FPU_ADD_S(xx, zz))));
    g.stf(at(0xB8), twice(FPU_ADD_S(yz, wx)));
    const float m20 = twice(FPU_ADD_S(zx, wy));
    g.stf(at(0xC0), m20);
    g.stf(at(0xC4), twice(FPU_SUB_S(yz, wx)));
    g.stf(at(0xC8), FPU_SUB_S(1.0f, twice(FPU_ADD_S(xx, yy))));
    g.st32(at(0xD0), 0);
    g.st32(at(0xD4), 0);
    g.st32(at(0xD8), 0);
    call(rdram, ctx, runtime, 0x2B4830u, {at(0x10), at(0)});
    const float distance = ctx->f[0];
    float f0 = distance; // f0 is left holding the last value the game computed
    // which side's limit is passed: 2 the +0x40 side, 1 the +0x54 side, 0 none; each kind passed adds a row
    auto passed = [&](float v) {
        f0 = v;
        return setCC(ctx, FPU_C_LT_S(0.0f, v));
    };
    uint32_t rows = 0;
    const uint32_t limits = g.ld32(joint + 0x4C);
    const uint32_t upper = g.ld32(limits + 0x40), lower = g.ld32(limits + 0x54);
    auto countIf = [&](uint32_t side) {
        if (side != 0)
            ++rows;
    };
    // linear
    uint32_t side = 0;
    if ((upper & 0x38) && passed(FPU_SUB_S(distance, g.ldf(limits + 0x44))))
        side = 2;
    else if ((lower & 0x38) && passed(FPU_SUB_S(distance, g.ldf(limits + 0x58))))
        side = 1;
    countIf(side);
    // twist: (1 - c^2) w^2 against c^2 x^2
    if ((upper & 1) || (lower & 1))
    {
        const float upperCos2 = FPU_MUL_S(g.ldf(limits + 0x48), g.ldf(limits + 0x48));
        const float lowerCos2 = FPU_MUL_S(g.ldf(limits + 0x5C), g.ldf(limits + 0x5C));
        auto twist = [&](float cos2) {
            const float ww = FPU_MUL_S(FPU_MUL_S(FPU_NEG_S(FPU_SUB_S(1.0f, cos2)), w), w);
            return FPU_ADD_S(ww, FPU_MUL_S(FPU_MUL_S(cos2, x), x));
        };
        f0 = upperCos2;
        side = 0;
        if ((upper & 1) && passed(twist(upperCos2)))
            side = 2;
        else if ((lower & 1) && passed(twist(lowerCos2)))
            side = 1;
        countIf(side);
    }
    // swing
    if ((upper & 6) || (lower & 6))
    {
        const float cap = g.ldf(reg(ctx, 28) - 0x7E00);
        const float s = FPU_SQRT_S(FPU_ADD_S(FPU_MUL_S(w, w), FPU_MUL_S(x, x)));
        // (the game also takes the square root of y^2 + z^2 here and does not use it)
        auto ratio = [&](float m, uint32_t limitAt) {
            const float limit = FPU_MIN_S(g.ldf(limits + limitAt), cap);
            return FPU_MUL_S(m, FPU_DIV_S(FPU_MUL_S(m, FPU_ADD_S(limit, 1.0f)), FPU_SUB_S(1.0f, limit)));
        };
        const float upperSwing = FPU_ADD_S(ratio(m10, 0x4C), ratio(m20, 0x50));
        const float lowerSwing = FPU_ADD_S(ratio(m10, 0x60), ratio(m20, 0x64));
        const float bound0 = FPU_MUL_S(twice(s), FPU_ADD_S(s, 1.0f));
        const float bound = FPU_MUL_S(bound0, bound0);
        f0 = upperSwing;
        side = 0;
        if ((upper & 6) && setCC(ctx, FPU_C_LT_S(bound, upperSwing)))
        {
            f0 = FPU_SQRT_S(FPU_DIV_S(1.0f, upperSwing)); // computed and not used
            side = 2;
        }
        else if ((lower & 6) && setCC(ctx, FPU_C_LT_S(bound, lowerSwing)))
        {
            f0 = FPU_SQRT_S(FPU_DIV_S(1.0f, lowerSwing));
            side = 1;
        }
        countIf(side);
    }
    ctx->f[0] = f0;
    ret(ctx, rows);
}
