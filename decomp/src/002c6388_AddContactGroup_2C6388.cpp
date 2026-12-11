// 0x2C6388 AddContactGroup_2C6388(state, world, hit, f12 maxDepth): turns one VU0 hit (two shape pointers) into
// the next contact group (state +0x2C, 0x120 bytes each, state +0x30 used of +0x34; their points from state +0x38,
// 16 bytes each, +0x3C used of +0x40). With no room for 16 more points or another group the state's overflow flag
// +0x78 is set and 0 returned. The group's points are tested by HitTestAndReact2D0D30_2D1230 when either shape's
// type flags (+8 -> +0x5C -> +0x40) have bit 0x10 (then LoadVu0CollisionData_2D4778 reloads the VU0 data), else by
// HitTestAndReact2CE908_2CEC78 (world +0x70 -> +4, f12 = maxDepth, f13 = state +0x74). A group is kept (1
// returned) when the test found something and its depth +0x110 is at most maxDepth: state +0x30 and +0x3C (each
// end's point count +0x54 / +0xD4 when 5 or more) move on, and each end (+0x58 / +0xD8) gets its shape's id (8
// bytes), +0xC word, three floats (+0x4C/+0x50/+0x54 of its geometry) and type flags. For a flat end (flag 0x40,
// geometry kind +0x48 not 0xE) the plane normal (+0x30) is turned by the shape's matrix (+0x10); unless kind bit 0
// is set, it is flipped when the other shape's extent along it (GetExtentInFrame_2AA0A8 to the stack) lies more on
// its far side. f0 is left at the last value the game used.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2C6388, AddContactGroup_2C6388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0), world = arg(ctx, 1), hit = arg(ctx, 2);
    const float maxDepth = ctx->f[12];
    const Frame frame(ctx, 0x90);
    auto at = [&](uint32_t off) { return frame.at(off); };
    const uint32_t pointsUsed = g.ld32(state + 0x3C);
    if (g.ld32(state + 0x40) < pointsUsed + 16 || g.ld32(state + 0x30) >= g.ld32(state + 0x34))
    {
        g.st32(state + 0x78, 1);
        ret(ctx, 0);
        return;
    }
    const uint32_t shapeA = g.ld32(hit), shapeB = g.ld32(hit + 4);
    const uint32_t group = g.ld32(state + 0x2C) + 0x120 * g.ld32(state + 0x30);
    auto typeFlags = [&](uint32_t shape) { return g.ld32(g.ld32(g.ld32(shape + 8) + 0x5C) + 0x40); };
    const uint32_t either = typeFlags(shapeA) | typeFlags(shapeB);
    g.st32(group + 0x50, g.ld32(state + 0x38) + pointsUsed * 16);
    const uint32_t space = g.ld32(world + 0x70);
    ctx->f[13] = g.ldf(state + 0x74);
    uint32_t found;
    if (either & 0x10)
    {
        ctx->f[12] = maxDepth;
        call(rdram, ctx, runtime, 0x2D1230u, {g.ld32(space + 4), hit, group});
        found = reg(ctx, 2);
        call(rdram, ctx, runtime, 0x2D4778u, {g.ld32(space + 4)});
    }
    else
    {
        ctx->f[12] = maxDepth;
        call(rdram, ctx, runtime, 0x2CEC78u, {g.ld32(space + 4), hit, group});
        found = reg(ctx, 2);
    }
    bool kept = false;
    if (found != 0)
    {
        ctx->f[0] = g.ldf(group + 0x110);
        kept = setCC(ctx, FPU_C_LE_S(ctx->f[0], maxDepth));
    }
    if (!kept)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t groupCount = g.ld32(state + 0x30) + 1;
    g.st32(state + 0x30, groupCount);
    if (groupCount >= g.ld32(state + 0x34))
        g.st32(state + 0x78, 1);
    if (g.ld16(group + 0x54) >= 5)
        g.st32(state + 0x3C, g.ld32(state + 0x3C) + g.ld16(group + 0x54));
    if (g.ld16(group + 0xD4) >= 5)
        g.st32(state + 0x3C, g.ld32(state + 0x3C) + g.ld16(group + 0xD4));
    // one end of the group (+0x58 + end x 0x80) from its shape; other is the other end's shape
    auto fillEnd = [&](uint32_t end, uint32_t shape, uint32_t other, uint32_t extentAt) {
        const uint32_t e = group + 0x80 * end;
        g.stu64(e + 0x58, g.ldu64(shape));
        g.st16(e + 0x7E, 0);
        const uint32_t geometry = g.ld32(shape + 8);
        g.st32(e + 0x78, g.ld32(geometry + 0x4C));
        g.st32(e + 0x6C, g.ld32(shape + 0xC));
        g.st32(e + 0x70, g.ld32(geometry + 0x54));
        const uint32_t flags = g.ld32(g.ld32(geometry + 0x5C) + 0x40);
        g.st16(e + 0x7C, flags);
        ctx->f[0] = g.ldf(geometry + 0x50);
        g.stf(e + 0x74, ctx->f[0]);
        if (!(flags & 0x40))
            return;
        const uint32_t kind = g.ld16(geometry + 0x48);
        g.st16(e + 0x7E, kind);
        if (kind == 0xE)
            return;
        // the plane normal through the shape's matrix
        const uint32_t m = g.ld32(shape + 0x10), normal = e + 0x60;
        const float g0 = g.ldf(geometry + 0x30), g1 = g.ldf(geometry + 0x34), g2 = g.ldf(geometry + 0x38);
        for (uint32_t c = 0; c < 12; c += 4)
        {
            const float last = FPU_MUL_S(g2, g.ldf(m + 0x20 + c));
            const float first = FPU_ADD_S(FPU_MUL_S(g0, g.ldf(m + c)), FPU_MUL_S(g1, g.ldf(m + 0x10 + c)));
            g.stf(normal + c, FPU_ADD_S(first, last));
            ctx->f[0] = last;
        }
        if (kind & 1)
            return;
        call(rdram, ctx, runtime, 0x2AA0A8u,
             {g.ld32(other + 8), g.ld32(other + 0x10), normal, at(extentAt), at(extentAt + 4)});
        // the plane's distance along the normal: the shape's position (matrix +0x30) plus the geometry's +0x10 offset
        const uint32_t m2 = g.ld32(shape + 0x10);
        const float n0 = g.ldf(normal), n1 = g.ldf(normal + 4), n2 = g.ldf(normal + 8);
        const float a = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(m2 + 0x30), n0), FPU_MUL_S(g.ldf(m2 + 0x34), n1)),
                                  FPU_MUL_S(g.ldf(m2 + 0x38), n2));
        const float b = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(geometry + 0x10), g.ldf(geometry + 0x30)),
                                            FPU_MUL_S(g.ldf(geometry + 0x14), g.ldf(geometry + 0x34))),
                                  FPU_MUL_S(g.ldf(geometry + 0x18), g.ldf(geometry + 0x38)));
        const float d = FPU_ADD_S(a, b);
        ctx->f[0] = d;
        const float below = FPU_SUB_S(d, g.ldf(at(extentAt))), above = FPU_SUB_S(g.ldf(at(extentAt + 4)), d);
        if (setCC(ctx, FPU_C_LT_S(above, below)))
        {
            ctx->f[0] = FPU_NEG_S(n0);
            g.stf(normal, ctx->f[0]);
            g.stf(normal + 4, FPU_NEG_S(n1));
            g.stf(normal + 8, FPU_NEG_S(n2));
        }
    };
    fillEnd(0, g.ld32(hit), g.ld32(hit + 4), 0);
    fillEnd(1, g.ld32(hit + 4), g.ld32(hit), 8);
    ret(ctx, 1);
}
