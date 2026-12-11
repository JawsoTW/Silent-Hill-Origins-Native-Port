// 0x2BA738 BuildJointRows_2BA738(solver, joint, f12 rate, f13 step): the constraint rows of a 6-axis joint (its
// settings at joint +0x4C: +0x3C the locked axes, bits 8/0x10/0x20 linear x/y/z, 1/2/4 angular; +0x8C the driven
// ones). GetJointBodyFrame_2BA138 gives each body's frame (A at stack +0x150, B at +0x190, position at +0x30 of
// each) and QuaternionProductHalfMatrix_2BA520 the relative rotation q (+0x230) with its half-angle matrix
// (+0x240). Each row starts as a copy of the template at 0x6AE668 (0x6C bytes) on the stack and goes to
// AddContactRow_2B91D8: locked linear axes (B's frame axes, the offset of A's anchor in B's frame as the error),
// locked angular x and swing y/z, a linear limit along the anchor offset (NormalizeOrUp_2B4830, limits +0x44 /
// +0x58), soft linear springs (+0x70 targets, +0x90/+0x94 stiffness and damping), angular motors towards the
// target orientation (joint +0x60) and spin (joint +0x8C), a twist limit and a swing cone limit. Spring rows get
// compliance and mixing from the stiffness/damping pair and the constants at gp-0x7E90...-0x7E0C. A joint giving
// no row gets one empty row. Ends with FinishSolverBlock_2B93E0 (its v0). The solver's pair list (solver +0xAC,
// +0xB8, +0xBC at index +0xF8) gets the bodies' ids (-1 for none). All the game's stack temporaries are kept.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2BA738, BuildJointRows_2BA738, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t solver = arg(ctx, 0), joint = arg(ctx, 1);
    const float rate = ctx->f[12], step = ctx->f[13];
    const float stepRate = FPU_MUL_S(step, rate);
    const Frame frame(ctx, 0x560);
    auto at = [&](uint32_t off) { return frame.at(off); };
    auto params = [&]() { return g.ld32(joint + 0x4C); };
    auto gpf = [&](int32_t off) { return g.ldf(reg(ctx, 28) + static_cast<uint32_t>(off)); };
    const float kMax = g.ldf(0x6B3A6Cu), kMin = g.ldf(0x6B3A70u); // +FLT_MAX / -FLT_MAX
    struct V3 { float x, y, z; };
    auto ld3 = [&](uint32_t a) { return V3{g.ldf(a), g.ldf(a + 4), g.ldf(a + 8)}; };
    auto st3 = [&](uint32_t a, const V3 &v) { g.stf(a, v.x); g.stf(a + 4, v.y); g.stf(a + 8, v.z); };
    auto neg3 = [&](uint32_t to, uint32_t from) { st3(to, {FPU_NEG_S(g.ldf(from)), FPU_NEG_S(g.ldf(from + 4)), FPU_NEG_S(g.ldf(from + 8))}); };
    auto copy3 = [&](uint32_t to, uint32_t from) { for (uint32_t k = 0; k < 12; k += 4) g.st32(to + k, g.ld32(from + k)); };
    auto cross = [&](const V3 &a, const V3 &b) {
        return V3{FPU_SUB_S(FPU_MUL_S(a.y, b.z), FPU_MUL_S(a.z, b.y)), FPU_SUB_S(FPU_MUL_S(a.z, b.x), FPU_MUL_S(a.x, b.z)),
                  FPU_SUB_S(FPU_MUL_S(a.x, b.y), FPU_MUL_S(a.y, b.x))};
    };
    auto dot = [&](const V3 &a, const V3 &b) {
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(a.x, b.x), FPU_MUL_S(a.y, b.y)), FPU_MUL_S(a.z, b.z));
    };
    auto newRow = [&](uint32_t row) { for (uint32_t o = 0; o < 0x6C; o += 4) g.st32(row + o, g.ld32(0x6AE668u + o)); };
    auto addRow = [&](uint32_t row) { call(rdram, ctx, runtime, 0x2B91D8u, {solver, row}); };
    uint32_t rows = 0;
    // a spring row's compliance (+0x48), mixing (+0x60) and spring term (+0x4C) from stiffness k at params +stiff and
    // damping at +stiff+4, with the constants at gp+limit / gp+scale / gp+mix; false (no row) without a spring
    auto spring = [&](uint32_t row, float zero, uint32_t stiff, int32_t limit, int32_t scale, int32_t mix) {
        const float k = g.ldf(params() + stiff);
        const float denom = FPU_ADD_S(FPU_MUL_S(step, k), g.ldf(params() + stiff + 4));
        if (!setCC(ctx, FPU_C_LT_S(zero, denom)))
            return false;
        const float inv = FPU_DIV_S(1.0f, denom);
        float compliance = FPU_MUL_S(stepRate, gpf(limit));
        compliance = setCC(ctx, FPU_C_LT_S(inv, compliance)) ? FPU_MUL_S(stepRate, gpf(scale)) : FPU_SUB_S(inv, stepRate);
        g.stf(row + 0x48, compliance);
        g.stf(row + 0x60, gpf(mix));
        g.stf(row + 0x4C, FPU_MUL_S(FPU_MUL_S(inv, step), g.ldf(params() + stiff)));
        return true;
    };
    // a rotation matrix from quaternion q (x, y, z, w) with the game's products at +products: xx yy zz _ yz zx xy _
    // wx wy wz
    auto quatMatrix = [&](float x, float y, float z, float w, uint32_t m, uint32_t products) {
        const float xx = FPU_MUL_S(x, x), yy = FPU_MUL_S(y, y), zz = FPU_MUL_S(z, z);
        const float yz = FPU_MUL_S(y, z), zx = FPU_MUL_S(z, x), xy = FPU_MUL_S(x, y);
        const float wx = FPU_MUL_S(w, x), wy = FPU_MUL_S(w, y), wz = FPU_MUL_S(w, z);
        const float pr[12] = {xx, yy, zz, 0, yz, zx, xy, 0, wx, wy, wz, 0};
        for (uint32_t i = 0; i < 12; ++i)
            if ((i & 3) != 3)
                g.stf(products + 4 * i, pr[i]);
        auto twice = [&](float v) { return FPU_ADD_S(v, v); };
        g.stf(m + 0x00, FPU_SUB_S(1.0f, twice(FPU_ADD_S(yy, zz))));
        g.stf(m + 0x04, twice(FPU_ADD_S(xy, wz)));
        g.stf(m + 0x08, twice(FPU_SUB_S(zx, wy)));
        g.st32(m + 0x0C, 3);
        g.stf(m + 0x10, twice(FPU_SUB_S(xy, wz)));
        g.stf(m + 0x14, FPU_SUB_S(1.0f, twice(FPU_ADD_S(xx, zz))));
        g.stf(m + 0x18, twice(FPU_ADD_S(yz, wx)));
        g.stf(m + 0x20, twice(FPU_ADD_S(zx, wy)));
        g.stf(m + 0x24, twice(FPU_SUB_S(yz, wx)));
        g.stf(m + 0x28, FPU_SUB_S(1.0f, twice(FPU_ADD_S(xx, yy))));
    };

    // the bodies' frames, the anchor offsets and the relative rotation
    setReg(ctx, 8, at(0x150));
    call(rdram, ctx, runtime, 0x2BA138u, {joint + 0x50, params() + 4, at(0x210), at(0x440)});
    const uint32_t bodyA = reg(ctx, 2);
    g.stf(at(0x44C), 0.0f);
    setReg(ctx, 8, at(0x190));
    call(rdram, ctx, runtime, 0x2BA138u, {joint + 0x58, params() + 0x20, at(0x220), at(0x444)});
    const uint32_t bodyB = reg(ctx, 2);
    g.stf(at(0x448), 0.0f);
    g.st32(at(0x450), g.ld32(at(0x44C)));
    g.st32(at(0x454), g.ld32(at(0x44C)));
    {
        const V3 anchor = ld3(at(0x180)), a = ld3(g.ld32(at(0x440))), b = ld3(g.ld32(at(0x444))), other = ld3(at(0x1C0));
        st3(at(0x280), {FPU_SUB_S(anchor.x, a.x), FPU_SUB_S(anchor.y, a.y), FPU_SUB_S(anchor.z, a.z)});
        st3(at(0x290), {FPU_SUB_S(anchor.x, b.x), FPU_SUB_S(anchor.y, b.y), FPU_SUB_S(anchor.z, b.z)});
        st3(at(0x270), {FPU_SUB_S(anchor.x, other.x), FPU_SUB_S(anchor.y, other.y), FPU_SUB_S(anchor.z, other.z)});
    }
    {
        const uint32_t ids = g.ld32(solver + 0xAC);
        g.st32(g.ld32(solver + 0xB8) + 4 * g.ld32(solver + 0xF8), 0);
        g.st32(solver + 0xBC, g.ld32(solver + 0xBC) + 1);
        const uint32_t pair = ids + 8 * g.ld32(solver + 0xF8);
        g.st32(pair, bodyA != 0 ? static_cast<uint32_t>(static_cast<int16_t>(g.ld16(bodyA + 0x20))) : 0xFFFFFFFFu);
        const uint32_t pair2 = g.ld32(solver + 0xAC) + 8 * g.ld32(solver + 0xF8);
        g.st32(pair2 + 4, bodyB != 0 ? static_cast<uint32_t>(static_cast<int16_t>(g.ld16(bodyB + 0x20))) : 0xFFFFFFFFu);
    }
    call(rdram, ctx, runtime, 0x2BA520u, {at(0x210), at(0x220), at(0x230), at(0x240)});
    const float qx = g.ldf(at(0x230)), qy = g.ldf(at(0x234)), qz = g.ldf(at(0x238)), qw = g.ldf(at(0x23C));
    quatMatrix(qx, qy, qz, qw, at(0x1D0), at(0x2C0));
    {
        const V3 offset = ld3(at(0x270));
        g.stf(at(0x200), dot(offset, ld3(at(0x190))));
        g.stf(at(0x208), dot(offset, ld3(at(0x1B0))));
        g.stf(at(0x204), dot(offset, ld3(at(0x1A0))));
    }
    g.st32(at(0x45C), at(0x2B0));
    g.st32(at(0x458), at(0x270));
    const uint32_t row = at(0), row2 = at(0x70), row3 = at(0xE0);
    auto hardLimits = [&](uint32_t r, int32_t mix) {
        g.stf(r + 0x5C, kMax);
        g.stf(r + 0x58, kMin);
        g.stf(r + 0x54, kMax);
        g.stf(r + 0x50, kMin);
        g.st32(r + 0x48, 0);
        g.st32(r + 0x4C, 0);
        g.stf(r + 0x60, gpf(mix));
    };
    // locked linear axes: along B's frame axes, the error is the anchor offset in B's frame
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (!(g.ld32(params() + 0x3C) & (8u << i)))
            continue;
        newRow(row);
        const uint32_t axisAt = at(0x190 + 16 * i);
        g.stf(row + 0x40, FPU_NEG_S(g.ldf(at(0x200) + 4 * i)));
        if (bodyA != 0)
        {
            neg3(row, axisAt);
            st3(at(0x2A0), cross(ld3(axisAt), ld3(at(0x280))));
            copy3(row + 0x10, at(0x2A0));
        }
        if (bodyB != 0)
        {
            copy3(row + 0x20, axisAt);
            st3(at(0x2A0), cross(ld3(at(0x290)), ld3(axisAt)));
            copy3(row + 0x30, at(0x2A0));
        }
        hardLimits(row, -0x7E90);
        ++rows;
        addRow(row);
    }
    // locked twist (angular x)
    if (g.ld32(params() + 0x3C) & 1)
    {
        newRow(row);
        g.stf(row + 0x40, FPU_NEG_S(qx));
        if (bodyA != 0)
            copy3(row + 0x10, at(0x24C));
        if (bodyB != 0)
            neg3(row + 0x30, at(0x24C));
        hardLimits(row, -0x7E8C);
        ++rows;
        addRow(row);
    }
    // locked swing: y (2), z (4) or both (6)
    const uint32_t swingLocks = g.ld32(params() + 0x3C) & 6;
    if (swingLocks == 2 || swingLocks == 4)
    {
        newRow(row);
        const uint32_t bAxis = swingLocks == 2 ? at(0x1A0) : at(0x1B0);
        g.stf(row + 0x40, g.ldf(swingLocks == 2 ? at(0x1E0) : at(0x1F0)));
        const V3 c = cross(ld3(at(0x150)), ld3(bAxis));
        g.stf(at(0x2A0), c.x);
        g.stf(at(0x2A8), c.z);
        g.stf(at(0x2A4), c.y);
        if (bodyA != 0)
            copy3(row + 0x10, at(0x2A0));
        if (bodyB != 0)
            neg3(row + 0x30, at(0x2A0));
        hardLimits(row, -0x7E88);
        ++rows;
        addRow(row);
    }
    else if (swingLocks == 6)
    {
        newRow(row);
        newRow(row2);
        g.stf(row + 0x40, FPU_NEG_S(qy));
        g.stf(row2 + 0x40, FPU_NEG_S(qz));
        if (bodyA != 0)
        {
            copy3(row + 0x10, at(0x258));
            copy3(row2 + 0x10, at(0x264));
        }
        if (bodyB != 0)
        {
            neg3(row + 0x30, at(0x258));
            neg3(row2 + 0x30, at(0x264));
        }
        hardLimits(row, -0x7E84);
        hardLimits(row2, -0x7E84);
        rows += 2;
        addRow(row);
        addRow(row2);
    }
    // a linear limit along the anchor offset: 2 past the upper end (+0x44), 1 past the lower (+0x58)
    call(rdram, ctx, runtime, 0x2B4830u, {at(0x2B0), at(0x270)});
    const float along = ctx->f[0];
    float past = 0.0f;
    uint32_t limitSide = 0;
    {
        const uint32_t p = params();
        if (g.ld32(p + 0x40) & 0x38)
        {
            past = FPU_SUB_S(along, g.ldf(p + 0x44));
            if (setCC(ctx, FPU_C_LT_S(0.0f, past)))
                limitSide = 2;
        }
        if (limitSide == 0 && (g.ld32(p + 0x54) & 0x38))
        {
            past = FPU_SUB_S(along, g.ldf(p + 0x58));
            if (setCC(ctx, FPU_C_LT_S(0.0f, past)))
                limitSide = 1;
        }
    }
    if (limitSide != 0)
    {
        newRow(row);
        g.stf(row + 0x40, FPU_NEG_S(past));
        const V3 axis = ld3(at(0x2B0));
        const V3 c1 = cross(ld3(at(0x280)), axis), c2 = cross(ld3(at(0x290)), axis);
        st3(at(0x2F0), c1);
        st3(at(0x300), c2);
        if (bodyA != 0)
        {
            st3(row, {FPU_NEG_S(axis.x), FPU_NEG_S(axis.y), FPU_NEG_S(axis.z)});
            st3(row + 0x10, {FPU_NEG_S(c1.x), FPU_NEG_S(c1.y), FPU_NEG_S(c1.z)});
        }
        if (bodyB != 0)
        {
            copy3(row + 0x20, at(0x2B0));
            copy3(row + 0x30, at(0x300));
        }
        // past the upper end with the lower one also on: the bounce term
        g.st32(row + 0x58, 0);
        if (limitSide == 2)
        {
            const uint32_t p = params();
            if (g.ld32(p + 0x54) & 0x38)
            {
                const float lower = g.ldf(p + 0x58);
                if (setCC(ctx, FPU_C_LT_S(0.0f, FPU_SUB_S(along, lower))) &&
                    !setCC(ctx, FPU_C_EQ_S(g.ldf(p + 0x68), kMax)))
                    g.stf(row + 0x58, FPU_MUL_S(g.ldf(p + 0x68), FPU_SUB_S(g.ldf(p + 0x44), lower)));
            }
        }
        g.st32(row + 0x50, 0);
        g.stf(row + 0x54, kMax);
        g.stf(row + 0x5C, kMax);
        if (limitSide != 1)
        {
            g.stf(row + 0x60, gpf(-0x7E74));
            ++rows;
            addRow(row);
        }
        else if (spring(row, g.ldf(row + 0x50), 0x68, -0x7E80, -0x7E7C, -0x7E78))
        {
            ++rows;
            addRow(row);
        }
    }
    // soft linear axes: towards the targets at params +0x70 (bit i), with the velocity target +0x7C (bit i << 8)
    // and force limit +0x98 (bit i << 16)
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t bit = 8u << i;
        if (g.ld32(params() + 0x3C) & bit)
            continue;
        const uint32_t mode = g.ld32(params() + 0x8C);
        if (!(mode & (bit << 8 | bit)))
            continue;
        newRow(row);
        if (mode & bit)
            g.stf(row + 0x40, FPU_SUB_S(g.ldf(joint + 0x70 + 4 * i), g.ldf(at(0x200) + 4 * i)));
        if (mode & bit << 8)
            g.stf(row + 0x44, FPU_NEG_S(g.ldf(joint + 0x7C + 4 * i)));
        if (mode & bit << 16)
        {
            g.stf(row + 0x5C, g.ldf(params() + 0x98));
            g.stf(row + 0x58, FPU_NEG_S(g.ldf(params() + 0x98)));
        }
        else
        {
            g.stf(row + 0x5C, kMax);
            g.stf(row + 0x58, kMin);
        }
        const uint32_t axisAt = at(0x190 + 16 * i);
        if (bodyA != 0)
        {
            neg3(row, axisAt);
            st3(row + 0x10, cross(ld3(axisAt), ld3(at(0x280))));
        }
        if (bodyB != 0)
        {
            copy3(row + 0x20, axisAt);
            st3(row + 0x30, cross(ld3(at(0x290)), ld3(axisAt)));
        }
        if (spring(row, 0.0f, 0x90, -0x7E70, -0x7E6C, -0x7E68))
        {
            ++rows;
            addRow(row);
        }
    }
    // angular motors (params +0x8C bits 1/2/4 target angle, 0x100/0x200/0x400 target spin, 0x10000.. force limit)
    const float tx = g.ldf(joint + 0x60), ty = g.ldf(joint + 0x64), tz = g.ldf(joint + 0x68), tw = g.ldf(joint + 0x6C);
    const uint32_t spinAt = at(0x310); // half the target spin times the target quaternion (x, y, z, w)
    bool motorsDone = !(g.ld32(params() + 0x8C) & 0x707);
    if (!motorsDone)
    {
        const float wx = g.ldf(joint + 0x8C), wy = g.ldf(joint + 0x90), wz = g.ldf(joint + 0x94);
        g.stf(spinAt + 0xC, FPU_MUL_S(FPU_SUB_S(FPU_SUB_S(FPU_MUL_S(FPU_NEG_S(tx), wx), FPU_MUL_S(ty, wy)), FPU_MUL_S(tz, wz)), 0.5f));
        g.stf(spinAt + 0x0, FPU_MUL_S(FPU_SUB_S(FPU_ADD_S(FPU_MUL_S(tw, wx), FPU_MUL_S(tz, wy)), FPU_MUL_S(ty, wz)), 0.5f));
        g.stf(spinAt + 0x8, FPU_MUL_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(ty, wx), FPU_MUL_S(tx, wy)), FPU_MUL_S(tw, wz)), 0.5f));
        g.stf(spinAt + 0x4, FPU_MUL_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(FPU_NEG_S(tz), wx), FPU_MUL_S(tw, wy)), FPU_MUL_S(tx, wz)), 0.5f));
    }
    const float hx = g.ldf(spinAt), hy = g.ldf(spinAt + 4), hz = g.ldf(spinAt + 8), hw = g.ldf(spinAt + 0xC);
    if (!motorsDone && !(g.ld32(params() + 0x3C) & 7) && (g.ld32(params() + 0x8C) & 0x7000000))
    {
        // all three angular axes free: one row per axis through the half-angle matrix
        motorsDone = true;
        g.stf(at(0x32C), FPU_SUB_S(FPU_MUL_S(qw, tw), FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(qx, tx), FPU_MUL_S(qy, ty)), FPU_MUL_S(qz, tz))));
        g.stf(at(0x320), FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(qy, tz), FPU_MUL_S(qz, ty)), FPU_MUL_S(tx, qw)), FPU_MUL_S(qx, tw)));
        g.stf(at(0x324), FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(qz, tx), FPU_MUL_S(qx, tz)), FPU_MUL_S(ty, qw)), FPU_MUL_S(qy, tw)));
        g.stf(at(0x328), FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(qx, ty), FPU_MUL_S(qy, tx)), FPU_MUL_S(tz, qw)), FPU_MUL_S(qz, tw)));
        g.stf(at(0x36C), FPU_SUB_S(FPU_MUL_S(qw, hw), FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(qx, hx), FPU_MUL_S(qy, hy)), FPU_MUL_S(qz, hz))));
        g.stf(at(0x360), FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(qy, hz), FPU_MUL_S(qz, hy)), FPU_MUL_S(hx, qw)), FPU_MUL_S(qx, hw)));
        g.stf(at(0x368), FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(qx, hy), FPU_MUL_S(qy, hx)), FPU_MUL_S(hz, qw)), FPU_MUL_S(qz, hw)));
        g.stf(at(0x364), FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(qz, hx), FPU_MUL_S(qx, hz)), FPU_MUL_S(hy, qw)), FPU_MUL_S(qy, hw)));
        for (uint32_t k = 0; k < 12; k += 4)
        {
            const float a = g.ldf(at(0x240) + k), b = g.ldf(at(0x24C) + k), c = g.ldf(at(0x258) + k), d = g.ldf(at(0x264) + k);
            g.stf(at(0x330) + k, FPU_SUB_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(tx, a), FPU_MUL_S(tw, b)), FPU_MUL_S(tz, c)), FPU_MUL_S(ty, d)));
            g.stf(at(0x33C) + k, FPU_ADD_S(FPU_ADD_S(FPU_SUB_S(FPU_MUL_S(ty, a), FPU_MUL_S(tz, b)), FPU_MUL_S(tw, c)), FPU_MUL_S(tx, d)));
            g.stf(at(0x348) + k, FPU_ADD_S(FPU_SUB_S(FPU_ADD_S(FPU_MUL_S(tz, a), FPU_MUL_S(ty, b)), FPU_MUL_S(tx, c)), FPU_MUL_S(tw, d)));
        }
        const uint32_t three[3] = {row, row2, row3};
        for (const uint32_t r : three)
            newRow(r);
        const uint32_t mode = g.ld32(params() + 0x8C);
        if (mode & 7)
            for (uint32_t i = 0; i < 3; ++i)
                g.stf(three[i] + 0x40, FPU_NEG_S(g.ldf(at(0x320) + 4 * i)));
        if (g.ld32(params() + 0x8C) & 0x700)
            for (uint32_t i = 0; i < 3; ++i)
                g.st32(three[i] + 0x44, g.ld32(at(0x360) + 4 * i));
        for (uint32_t i = 0; i < 3; ++i)
        {
            const uint32_t p = params();
            if (g.ld32(p + 0x8C) & 0x70000)
            {
                g.stf(three[i] + 0x58, FPU_NEG_S(g.ldf(p + 0xB0)));
                g.stf(three[i] + 0x5C, g.ldf(p + 0xB0));
            }
            else
            {
                g.stf(three[i] + 0x58, kMin);
                g.stf(three[i] + 0x5C, kMax);
            }
            g.st32(three[i] + 0x50, 0);
            g.st32(three[i] + 0x54, 0);
            if (bodyA != 0)
                copy3(three[i] + 0x10, at(0x330) + 12 * i);
            if (bodyB != 0)
                neg3(three[i] + 0x30, at(0x330) + 12 * i);
        }
        const float k = g.ldf(params() + 0xA8);
        const float denom = FPU_ADD_S(FPU_MUL_S(step, k), g.ldf(params() + 0xAC));
        if (setCC(ctx, FPU_C_LT_S(0.0f, denom)))
        {
            const float inv = FPU_DIV_S(1.0f, denom);
            float compliance = FPU_MUL_S(stepRate, gpf(-0x7E64));
            compliance = setCC(ctx, FPU_C_LT_S(inv, compliance)) ? FPU_MUL_S(stepRate, gpf(-0x7E60)) : FPU_SUB_S(inv, stepRate);
            const float term = FPU_MUL_S(FPU_MUL_S(inv, step), g.ldf(params() + 0xA8));
            for (const uint32_t r : three)
            {
                g.stf(r + 0x48, compliance);
                g.stf(r + 0x60, gpf(-0x7E5C));
                g.stf(r + 0x4C, term);
            }
            rows += 3;
            for (const uint32_t r : three)
                addRow(r);
        }
    }
    if (!motorsDone)
    {
        const float r00 = g.ldf(at(0x1D0));
        // twist (angular x) when not locked
        if (!(g.ld32(params() + 0x3C) & 1) && (g.ld32(params() + 0x8C) & 0x101))
        {
            const float halfCos = FPU_DIV_S(1.0f, FPU_SQRT_S(FPU_MUL_S(FPU_ADD_S(r00, 1.0f), 0.5f)));
            const float targetLen = FPU_DIV_S(1.0f, FPU_SQRT_S(FPU_ADD_S(FPU_MUL_S(tw, tw), FPU_MUL_S(tx, tx))));
            const float scale = FPU_MUL_S(halfCos, targetLen);
            const float sinPart = FPU_MUL_S(scale, FPU_SUB_S(FPU_MUL_S(tw, qw), FPU_MUL_S(tx, qx)));
            const float f5 = FPU_MUL_S(sinPart, halfCos), f7 = FPU_NEG_S(sinPart);
            newRow(row);
            if (g.ld32(params() + 0x8C) & 1)
                g.stf(row + 0x40, FPU_MUL_S(scale, FPU_ADD_S(FPU_MUL_S(tx, qw), FPU_MUL_S(tw, qx))));
            if (g.ld32(params() + 0x8C) & 0x100)
                g.stf(row + 0x44, FPU_MUL_S(FPU_MUL_S(f7, targetLen), FPU_SUB_S(FPU_MUL_S(tw, hx), FPU_MUL_S(tx, hw))));
            if (g.ld32(params() + 0x8C) & 0x10000)
            {
                g.stf(row + 0x58, FPU_NEG_S(g.ldf(params() + 0xA4)));
                g.stf(row + 0x5C, g.ldf(params() + 0xA4));
            }
            else
            {
                g.stf(row + 0x58, kMin);
                g.stf(row + 0x5C, kMax);
            }
            g.st32(row + 0x50, 0);
            g.st32(row + 0x54, 0);
            const float ka = FPU_MUL_S(f5, qx), kb = FPU_MUL_S(FPU_MUL_S(f7, halfCos), qw);
            const V3 a = ld3(at(0x240)), b = ld3(at(0x24C));
            g.stf(at(0x2A0), FPU_ADD_S(FPU_MUL_S(a.x, ka), FPU_MUL_S(b.x, kb)));
            g.stf(at(0x2A8), FPU_ADD_S(FPU_MUL_S(a.z, ka), FPU_MUL_S(b.z, kb)));
            g.stf(at(0x2A4), FPU_ADD_S(FPU_MUL_S(a.y, ka), FPU_MUL_S(b.y, kb)));
            if (bodyA != 0)
                copy3(row + 0x10, at(0x2A0));
            if (bodyB != 0)
                neg3(row + 0x30, at(0x2A0));
            if (spring(row, 0.0f, 0x9C, -0x7E58, -0x7E54, -0x7E50))
            {
                ++rows;
                addRow(row);
            }
        }
        // swing (angular y / z) when not locked
        const uint32_t freeSwing = ~(g.ld32(params() + 0x3C) & 6);
        if (g.ld32(params() + 0x8C) & 0x606)
        {
            const float r00b = g.ldf(at(0x1D0));
            const float c1 = FPU_ADD_S(r00b, 1.0f);
            const float twiceC1 = FPU_ADD_S(c1, c1);
            const float t4 = FPU_MUL_S(FPU_ADD_S(FPU_MUL_S(tw, tw), FPU_MUL_S(tx, tx)), 4.0f);
            const float rootC = FPU_SQRT_S(twiceC1), rootT = FPU_SQRT_S(t4);
            const float halfT = FPU_MUL_S(t4, 0.5f);
            const float swingScale = FPU_DIV_S(1.0f, FPU_ADD_S(c1, rootC));
            const float targetScale = FPU_DIV_S(1.0f, FPU_ADD_S(halfT, rootT));
            const float swingRate = FPU_DIV_S(FPU_ADD_S(rootC, 1.0f),
                                              FPU_MUL_S(c1, FPU_ADD_S(FPU_ADD_S(twiceC1, twiceC1), FPU_MUL_S(FPU_ADD_S(r00b, 3.0f), rootC))));
            const float targetRate = FPU_DIV_S(FPU_ADD_S(rootT, 1.0f),
                                               FPU_MUL_S(t4, FPU_MUL_S(FPU_ADD_S(FPU_ADD_S(t4, t4), FPU_MUL_S(FPU_ADD_S(halfT, 2.0f), rootT)), 0.5f)));
            const uint32_t target = at(0x3B0);
            quatMatrix(tx, ty, tz, tw, target, at(0x3F0));
            g.st32(at(0x3E0), 0);
            g.st32(at(0x3E4), 0);
            g.st32(at(0x3E8), 0);
            st3(at(0x3A0), cross(ld3(joint + 0x8C), V3{g.ldf(target), g.ldf(target + 4), g.ldf(target + 8)}));
            const V3 a0 = ld3(at(0x150));
            st3(at(0x370), cross(a0, ld3(at(0x190))));
            st3(at(0x380), cross(a0, ld3(at(0x1A0))));
            st3(at(0x390), cross(a0, ld3(at(0x1B0))));
            // one swing row: axis 1 (y) or 2 (z)
            auto swingRow = [&](uint32_t axis, int32_t threshold, int32_t limit, int32_t scale, int32_t mix) {
                if (!setCC(ctx, FPU_C_LT_S(gpf(threshold), twiceC1)))
                    return;
                newRow(row);
                const float rAxis = g.ldf(at(0x1D0) + 0x10 * axis);
                const float tAxis = g.ldf(target + 4 * axis);
                if (g.ld32(params() + 0x8C) & (1u << axis))
                    g.stf(row + 0x40, FPU_SUB_S(FPU_MUL_S(rAxis, swingScale), FPU_MUL_S(tAxis, targetScale)));
                {
                    const float spin = FPU_MUL_S(FPU_MUL_S(g.ldf(at(0x3A0)), g.ldf(target + 4 * axis)), targetRate);
                    const float value = FPU_SUB_S(FPU_MUL_S(g.ldf(at(0x3A0) + 4 * axis), targetScale), spin);
                    if (g.ld32(params() + 0x8C) & (0x100u << axis))
                        g.stf(row + 0x44, value);
                }
                const uint32_t vAt = at(0x370) + 0x10 * axis;
                const float k = FPU_MUL_S(g.ldf(at(0x1D0) + 0x10 * axis), swingRate);
                const V3 base = ld3(at(0x370)), v = ld3(vAt);
                g.stf(vAt, FPU_ADD_S(FPU_MUL_S(v.x, swingScale), FPU_MUL_S(base.x, k)));
                g.stf(vAt + 8, FPU_ADD_S(FPU_MUL_S(v.z, swingScale), FPU_MUL_S(base.z, k)));
                g.stf(vAt + 4, FPU_ADD_S(FPU_MUL_S(v.y, swingScale), FPU_MUL_S(base.y, k)));
                if (bodyA != 0)
                    copy3(row + 0x10, vAt);
                if (bodyB != 0)
                    neg3(row + 0x30, vAt);
                const uint32_t p = params();
                if (g.ld32(p + 0x8C) & (0x10000u << axis))
                {
                    g.stf(row + 0x58, FPU_NEG_S(g.ldf(p + 0xB0)));
                    g.stf(row + 0x5C, g.ldf(p + 0xB0));
                }
                else
                {
                    g.stf(row + 0x58, kMin);
                    g.stf(row + 0x5C, kMax);
                }
                g.st32(row + 0x50, 0);
                g.st32(row + 0x54, 0);
                if (spring(row, g.ldf(row + 0x50), 0xA8, limit, scale, mix))
                {
                    ++rows;
                    addRow(row);
                }
            };
            if (freeSwing & 2)
                swingRow(1, -0x7E4C, -0x7E48, -0x7E44, -0x7E40);
            if (freeSwing & 4)
                swingRow(2, -0x7E3C, -0x7E38, -0x7E34, -0x7E30);
        }
    }
    // twist limit: params +0x48 / +0x5C (the cosines of the limits), on with bit 1 of +0x40 / +0x54
    {
        const uint32_t p = params();
        const float upper = g.ldf(p + 0x48), lower = g.ldf(p + 0x5C);
        const float lower2 = FPU_MUL_S(lower, lower), upper2 = FPU_MUL_S(upper, upper);
        float past = 0.0f;
        uint32_t side = 0;
        if (g.ld32(p + 0x40) & 1)
        {
            past = FPU_ADD_S(FPU_MUL_S(FPU_MUL_S(FPU_NEG_S(FPU_SUB_S(1.0f, upper2)), qw), qw), FPU_MUL_S(FPU_MUL_S(upper2, qx), qx));
            if (setCC(ctx, FPU_C_LT_S(0.0f, past)))
                side = 2;
        }
        if (side == 0 && (g.ld32(p + 0x54) & 1))
        {
            past = FPU_ADD_S(FPU_MUL_S(FPU_MUL_S(FPU_NEG_S(FPU_SUB_S(1.0f, lower2)), qw), qw), FPU_MUL_S(FPU_MUL_S(lower2, qx), qx));
            if (setCC(ctx, FPU_C_LT_S(0.0f, past)))
                side = 1;
        }
        if (side != 0)
        {
            const float c2 = side == 2 ? upper2 : lower2;
            newRow(row);
            const float twice = FPU_ADD_S(FPU_SUB_S(1.0f, c2), FPU_SUB_S(1.0f, c2));
            g.stf(row + 0x40, past);
            const float ka = FPU_MUL_S(twice, qw), kb = FPU_MUL_S(c2, FPU_MUL_S(qx, -2.0f));
            const V3 a = ld3(at(0x240)), b = ld3(at(0x24C));
            g.stf(at(0x2A8), FPU_ADD_S(FPU_MUL_S(a.z, ka), FPU_MUL_S(b.z, kb)));
            g.stf(at(0x2A0), FPU_ADD_S(FPU_MUL_S(a.x, ka), FPU_MUL_S(b.x, kb)));
            g.stf(at(0x2A4), FPU_ADD_S(FPU_MUL_S(a.y, ka), FPU_MUL_S(b.y, kb)));
            if (bodyA != 0)
                copy3(row + 0x10, at(0x2A0));
            if (bodyB != 0)
                neg3(row + 0x30, at(0x2A0));
            g.st32(row + 0x5C, 0);
            g.stf(row + 0x58, kMin);
            if (side != 1)
            {
                g.stf(row + 0x50, kMin);
                g.stf(row + 0x60, gpf(-0x7E20));
                g.st32(row + 0x54, 0);
                ++rows;
                addRow(row);
            }
            else if (spring(row, g.ldf(row + 0x5C), 0x74, -0x7E2C, -0x7E28, -0x7E24))
            {
                g.st32(row + 0x50, 0);
                g.st32(row + 0x54, 0);
                ++rows;
                addRow(row);
            }
        }
    }
    // swing cone limit: the cone's half-angle tangents from params +0x4C/+0x50 (upper, on with bits 6 of +0x40) and
    // +0x60/+0x64 (lower, bits 6 of +0x54), each at most gp-0x7E1C
    {
        const uint32_t p = params();
        const float cap = gpf(-0x7E1C);
        const float lowY = FPU_MIN_S(g.ldf(p + 0x60), cap), lowZ = FPU_MIN_S(g.ldf(p + 0x64), cap);
        const float upY = FPU_MIN_S(g.ldf(p + 0x4C), cap), upZ = FPU_MIN_S(g.ldf(p + 0x50), cap);
        const float twistLen = FPU_SQRT_S(FPU_ADD_S(FPU_MUL_S(qw, qw), FPU_MUL_S(qx, qx)));
        const float swingLen = FPU_SQRT_S(FPU_ADD_S(FPU_MUL_S(qy, qy), FPU_MUL_S(qz, qz)));
        const float r10 = g.ldf(at(0x1E0)), r20 = g.ldf(at(0x1F0));
        const float upYk = FPU_DIV_S(FPU_MUL_S(r10, FPU_ADD_S(upY, 1.0f)), FPU_SUB_S(1.0f, upY));
        const float lowYk = FPU_DIV_S(FPU_MUL_S(r10, FPU_ADD_S(lowY, 1.0f)), FPU_SUB_S(1.0f, lowY));
        const float lowZk = FPU_DIV_S(FPU_MUL_S(r20, FPU_ADD_S(lowZ, 1.0f)), FPU_SUB_S(1.0f, lowZ));
        const float upZk = FPU_DIV_S(FPU_MUL_S(r20, FPU_ADD_S(upZ, 1.0f)), FPU_SUB_S(1.0f, upZ));
        const float twistLen1 = FPU_ADD_S(twistLen, 1.0f);
        const float swing2 = FPU_MUL_S(FPU_ADD_S(swingLen, swingLen), twistLen);
        const float bound = FPU_MUL_S(FPU_ADD_S(twistLen, twistLen), twistLen1);
        const float bound2 = FPU_MUL_S(bound, bound);
        const float inv1 = FPU_DIV_S(1.0f, twistLen1);
        const float lowerSum = FPU_ADD_S(FPU_MUL_S(r10, lowYk), FPU_MUL_S(r20, lowZk));
        const float upperSum = FPU_ADD_S(FPU_MUL_S(r10, upYk), FPU_MUL_S(r20, upZk));
        uint32_t side = 0;
        float upperInv = 0.0f, root = 0.0f, err = 0.0f;
        if ((g.ld32(p + 0x40) & 6) && setCC(ctx, FPU_C_LT_S(bound2, upperSum)))
        {
            upperInv = FPU_DIV_S(1.0f, upperSum);
            root = FPU_SQRT_S(upperInv);
            g.stf(at(0x44C), root);
            err = FPU_SUB_S(FPU_MUL_S(swingLen, inv1), FPU_MUL_S(swing2, root));
            side = 2;
        }
        else if ((g.ld32(p + 0x54) & 6) && setCC(ctx, FPU_C_LT_S(bound2, lowerSum)))
        {
            const float lowerInv = FPU_DIV_S(1.0f, lowerSum);
            g.stf(at(0x448), lowerInv);
            root = FPU_SQRT_S(lowerInv);
            g.stf(at(0x450), root);
            err = FPU_SUB_S(FPU_MUL_S(swingLen, inv1), FPU_MUL_S(swing2, root));
            side = 1;
        }
        if (side != 0)
        {
            g.stf(at(0x454), err);
            const float ky = side == 2 ? upYk : lowYk, kz = side == 2 ? upZk : lowZk;
            const float inv = side == 2 ? upperInv : g.ldf(at(0x448));
            const float r = side == 2 ? g.ldf(at(0x44C)) : g.ldf(at(0x450));
            const float s = FPU_MUL_S(FPU_MUL_S(swing2, inv), r);
            const float k0 = FPU_DIV_S(FPU_SUB_S(FPU_MUL_S(g.ldf(at(0x1D0)), r), FPU_MUL_S(inv1, 0.5f)), swing2);
            const float k1 = FPU_MUL_S(s, ky), k2 = FPU_MUL_S(s, kz);
            const V3 b0 = ld3(at(0x190)), b1 = ld3(at(0x1A0)), b2 = ld3(at(0x1B0));
            const V3 v{FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(b0.x, k0), FPU_MUL_S(b1.x, k1)), FPU_MUL_S(b2.x, k2)),
                       FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(b0.y, k0), FPU_MUL_S(b1.y, k1)), FPU_MUL_S(b2.y, k2)),
                       FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(b0.z, k0), FPU_MUL_S(b1.z, k1)), FPU_MUL_S(b2.z, k2))};
            st3(at(0x420), v);
            st3(at(0x430), cross(v, ld3(at(0x150))));
            newRow(row);
            g.stf(row + 0x40, FPU_NEG_S(g.ldf(at(0x454))));
            if (bodyA != 0)
                copy3(row + 0x10, at(0x430));
            if (bodyB != 0)
                neg3(row + 0x30, at(0x430));
            g.st32(row + 0x58, 0);
            g.stf(row + 0x5C, kMax);
            if (side != 1)
            {
                g.stf(row + 0x54, kMax);
                g.stf(row + 0x60, gpf(-0x7E0C));
                g.st32(row + 0x50, 0);
                ++rows;
                addRow(row);
            }
            else if (spring(row, g.ldf(row + 0x58), 0x80, -0x7E18, -0x7E14, -0x7E10))
            {
                g.st32(row + 0x50, 0);
                g.st32(row + 0x54, 0);
                ++rows;
                addRow(row);
            }
        }
    }
    if (rows == 0) // an empty row
    {
        newRow(row);
        g.stf(row + 0x58, kMin);
        g.stf(row + 0x5C, kMax);
        g.st32(row + 0x50, 0);
        g.st32(row + 0x54, 0);
        g.st32(row + 0x60, 0);
        addRow(row);
    }
    call(rdram, ctx, runtime, 0x2B93E0u, {solver});
    retVoid(ctx);
}
