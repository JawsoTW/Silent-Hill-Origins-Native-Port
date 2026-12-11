// 0x2B9620 BuildContactRows_2B9620(solver, joint, f12 step): turns a contact joint into solver rows. The joint
// holds up to +0xAC contacts from +0xC, each 0x28 bytes: position, depth +0xC, surface +0x10, normal +0x14. Bodies
// A and B come from the cells +0xB8 / +0xC0 in the tables +0xB4 / +0xBC (0xFFFF none); their positions are at the
// end of their frames. The axis is the joint's +0..+8. The solver records the bodies' ids (+0x20) in its pair list
// (+0xAC, at +0xF8) and counts +0xBC. For each contact, unless its surface's +0x20 has bit 3: velocities at the
// point (PointVelocity_2ADF58) give the relative motion D, or -normal when the normal is long. Rows are added
// through AddContactRow_2B91D8: the normal row (depth only when it is not positive, bounce when D along the axis
// is below step x a constant, the surface's or joint's bounds). Unless joint +0xCE bit 0 is set, two friction rows
// follow along tangents T1 and T2: the surface's +0xC (bit 0), or the axis x D normalized, or an axis x a fixed
// vector when that is short, rotated 45 degrees. Their limits come from the surface (bits 1, 4) or joint +0xC4 x
// +0xD0 x a count- based table. FinishSolverBlock_2B93E0 ends it. Constants are read through gp as the game does.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2B9620, BuildContactRows_2B9620, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t solver = arg(ctx, 0), joint = arg(ctx, 1);
    const float step = ctx->f[12];
    const Frame frame(ctx, 0x220);
    auto at = [&](uint32_t off) { return frame.at(off); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t row = at(0), velA = at(0xB0), velB = at(0xC0), ra = at(0x90), rb = at(0xA0), d = at(0xD0);
    const uint32_t t1 = at(0x70), t2 = at(0x80), e = at(0xE0), f = at(0xF0);
    const float softness = FPU_MUL_S(g.ldf(joint + 0xD0), g.ldf(0x6AE6E8u + 4 * g.ld32(joint + 0xAC)));
    g.st32(at(0x104), 0x6AE6D8u); // (the origin, for a missing body)
    g.st32(at(0x100), g.ld32(at(0x104)));
    auto bodyOf = [&](uint32_t tableAt, uint32_t cellAt) -> uint32_t {
        const uint32_t cell = g.ld16(joint + cellAt);
        return cell == 0xFFFF ? 0u : g.ld32(g.ld32(g.ld32(joint + tableAt) + 0x10) + cell * 0xC + 4);
    };
    const uint32_t bodyA = bodyOf(0xB4, 0xB8), bodyB = bodyOf(0xBC, 0xC0);
    auto positionOf = [&](uint32_t body) {
        return g.ld32(g.ld32(g.ld32(body) + 0x10)) + g.ld32(body + 4) * 64 + 0x30;
    };
    if (bodyA != 0)
        g.st32(at(0x100), positionOf(bodyA));
    if (bodyB != 0)
        g.st32(at(0x104), positionOf(bodyB));
    const uint32_t pair = g.ld32(solver + 0xF8);
    g.st32(g.ld32(solver + 0xB8) + 4 * pair, 0);
    g.st32(solver + 0xBC, g.ld32(solver + 0xBC) + 1);
    g.st32(g.ld32(solver + 0xAC) + 8 * g.ld32(solver + 0xF8),
           bodyA != 0 ? static_cast<int16_t>(g.ld16(bodyA + 0x20)) : -1);
    g.st32(g.ld32(solver + 0xAC) + 8 * g.ld32(solver + 0xF8) + 4,
           bodyB != 0 ? static_cast<int16_t>(g.ld16(bodyB + 0x20)) : -1);
    g.st32(at(0x108), 0);
    // the row's two angular parts: ra x v (body A) and v x rb with -v (body B)
    auto angular = [&](uint32_t v) {
        const float v0 = g.ldf(v), v1 = g.ldf(v + 4), v2 = g.ldf(v + 8);
        if (bodyA != 0)
        {
            for (uint32_t o = 0; o < 12; o += 4)
                g.st32(row + o, g.ld32(v + o));
            const float r0 = g.ldf(ra), r1 = g.ldf(ra + 4), r2 = g.ldf(ra + 8);
            g.stf(row + 0x10, FPU_SUB_S(FPU_MUL_S(r1, v2), FPU_MUL_S(r2, v1)));
            g.stf(row + 0x18, FPU_SUB_S(FPU_MUL_S(r0, v1), FPU_MUL_S(r1, v0)));
            g.stf(row + 0x14, FPU_SUB_S(FPU_MUL_S(r2, v0), FPU_MUL_S(r0, v2)));
        }
        if (bodyB != 0)
        {
            g.stf(row + 0x20, FPU_NEG_S(v0));
            g.stf(row + 0x24, FPU_NEG_S(v1));
            g.stf(row + 0x28, FPU_NEG_S(v2));
            const float r0 = g.ldf(rb), r1 = g.ldf(rb + 4), r2 = g.ldf(rb + 8);
            g.stf(row + 0x34, FPU_SUB_S(FPU_MUL_S(v2, r0), FPU_MUL_S(v0, r2)));
            g.stf(row + 0x38, FPU_SUB_S(FPU_MUL_S(v0, r1), FPU_MUL_S(v1, r0)));
            g.stf(row + 0x30, FPU_SUB_S(FPU_MUL_S(v1, r2), FPU_MUL_S(v2, r1)));
        }
    };
    auto dotD = [&](uint32_t v) {
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(d), g.ldf(v)), FPU_MUL_S(g.ldf(d + 4), g.ldf(v + 4))),
                         FPU_MUL_S(g.ldf(d + 8), g.ldf(v + 8)));
    };
    auto addRow = [&]() { call(rdram, ctx, runtime, 0x2B91D8u, {solver, row}); };
    const float tiny = g.ldf(gp - 0x7EA4), noFriction = g.ldf(gp - 0x7EA0), bounceAt = g.ldf(gp - 0x7E9C);
    const float nearAxis = g.ldf(gp - 0x7E98), halfRoot2 = g.ldf(gp - 0x7E94), unbounded = g.ldf(0x6B3A68u);
    if (g.ld32(joint + 0xAC) != 0) // the two velocity buffers' addresses, kept on the stack
    {
        g.st32(at(0x10C), velA);
        g.st32(at(0x110), velB);
    }
    for (uint32_t i = 0; i < g.ld32(joint + 0xAC); g.st32(at(0x108), ++i))
    {
        const uint32_t contact = joint + 0xC + 0x28 * i, surface = g.ld32(contact + 0x10);
        call(rdram, ctx, runtime, 0x3124F4u, {velA, 0, 0xC});
        call(rdram, ctx, runtime, 0x3124F4u, {velB, 0, 0xC});
        const uint32_t flags = surface != 0 ? g.ld32(surface + 0x20) : 0u;
        if (flags & 8)
            continue;
        const uint32_t posA = g.ld32(at(0x100)), posB = g.ld32(at(0x104));
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(ra + o, FPU_SUB_S(g.ldf(contact + o), g.ldf(posA + o)));
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(rb + o, FPU_SUB_S(g.ldf(contact + o), g.ldf(posB + o)));
        if (bodyA != 0)
            call(rdram, ctx, runtime, 0x2ADF58u, {bodyA, contact, velA});
        if (bodyB != 0)
            call(rdram, ctx, runtime, 0x2ADF58u, {bodyB, contact, velB});
        const uint32_t normal = contact + 0x14;
        const float n0 = g.ldf(normal), n1 = g.ldf(normal + 4), n2 = g.ldf(normal + 8);
        const float normalSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(n0, n0), FPU_MUL_S(n1, n1)), FPU_MUL_S(n2, n2));
        const bool longNormal = !setCC(ctx, FPU_C_LT_S(normalSq, tiny));
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(d + o, longNormal ? FPU_NEG_S(g.ldf(normal + o)) : FPU_SUB_S(g.ldf(velA + o), g.ldf(velB + o)));

        // the normal row
        angular(joint);
        const float depth = g.ldf(contact + 0xC);
        g.stf(at(0x40), setCC(ctx, FPU_C_LE_S(depth, 0.0f)) ? depth : 0.0f);
        if (flags & 4)
        {
            g.st32(at(0x48), g.ld32(surface));
            g.st32(at(0x60), g.ld32(surface + 8));
            g.st32(at(0x4C), g.ld32(surface + 4));
        }
        else
        {
            g.st32(at(0x48), 0);
            g.st32(at(0x4C), 0);
            g.stf(at(0x60), noFriction);
        }
        const float bounce = (flags & 0x20) ? g.ldf(surface + 0x18) : g.ldf(joint + 0xC8);
        const float limit = FPU_MUL_S(step, bounceAt);
        const float along = dotD(joint);
        g.stf(at(0x5C), unbounded);
        g.st32(at(0x58), 0);
        g.stf(at(0x54), unbounded);
        g.st32(at(0x50), 0);
        g.stf(at(0x44), setCC(ctx, FPU_C_LT_S(along, limit)) ? FPU_MUL_S(FPU_NEG_S(bounce), along) : 0.0f);
        addRow();
        if (g.ld16(joint + 0xCE) & 1)
            continue;

        // the two friction rows
        for (uint32_t o : {0x40u, 0x60u, 0x44u, 0x4Cu, 0x54u, 0x50u})
            g.st32(at(o), 0);
        const float a0 = g.ldf(joint), a1 = g.ldf(joint + 4), a2 = g.ldf(joint + 8);
        if (flags & 1) // the surface's own direction
        {
            for (uint32_t o = 0; o < 12; o += 4)
                g.st32(t1 + o, g.ld32(surface + 0xC + o));
            const float x = g.ldf(t1), y = g.ldf(t1 + 4), z = g.ldf(t1 + 8);
            g.stf(t2, FPU_SUB_S(FPU_MUL_S(y, a2), FPU_MUL_S(z, a1)));
            g.stf(t2 + 8, FPU_SUB_S(FPU_MUL_S(x, a1), FPU_MUL_S(y, a0)));
            g.stf(t2 + 4, FPU_SUB_S(FPU_MUL_S(z, a0), FPU_MUL_S(x, a2)));
        }
        else
        {
            const float d0 = g.ldf(d), d1 = g.ldf(d + 4), d2 = g.ldf(d + 8);
            float e0 = FPU_SUB_S(FPU_MUL_S(a1, d2), FPU_MUL_S(a2, d1));
            float e1 = FPU_SUB_S(FPU_MUL_S(a2, d0), FPU_MUL_S(a0, d2));
            float e2 = FPU_SUB_S(FPU_MUL_S(a0, d1), FPU_MUL_S(a1, d0));
            g.stf(e, e0);
            g.stf(e + 4, e1);
            g.stf(e + 8, e2);
            const float eSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(e0, e0), FPU_MUL_S(e1, e1)), FPU_MUL_S(e2, e2));
            if (setCC(ctx, FPU_C_LT_S(eSq, tiny))) // the axis x a fixed vector instead
            {
                auto fixed = [&]() {
                    return setCC(ctx, FPU_C_LT_S(FPU_ABS_S(g.ldf(joint)), nearAxis)) ? 0x6AE700u : 0x6AE710u;
                };
                const float p = FPU_MUL_S(g.ldf(joint + 4), g.ldf(fixed() + 8));
                g.stf(e, FPU_SUB_S(p, FPU_MUL_S(g.ldf(joint + 8), g.ldf(fixed() + 4))));
                const float q = FPU_MUL_S(g.ldf(joint + 8), g.ldf(fixed()));
                g.stf(e + 4, FPU_SUB_S(q, FPU_MUL_S(g.ldf(joint), g.ldf(fixed() + 8))));
                const float r = FPU_MUL_S(g.ldf(joint), g.ldf(fixed() + 4));
                g.stf(e + 8, FPU_SUB_S(r, FPU_MUL_S(g.ldf(joint + 4), g.ldf(fixed()))));
            }
            e0 = g.ldf(e);
            e1 = g.ldf(e + 4);
            e2 = g.ldf(e + 8);
            const float len2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(e0, e0), FPU_MUL_S(e1, e1)), FPU_MUL_S(e2, e2));
            const float k = FPU_RSQRT_S(1.0f, len2);
            e0 = FPU_MUL_S(e0, k);
            e2 = FPU_MUL_S(e2, k);
            e1 = FPU_MUL_S(e1, k);
            g.stf(e, e0);
            g.stf(e + 8, e2);
            g.stf(e + 4, e1);
            const float f2 = FPU_SUB_S(FPU_MUL_S(e0, a1), FPU_MUL_S(e1, a0));
            const float f0 = FPU_SUB_S(FPU_MUL_S(e1, a2), FPU_MUL_S(e2, a1));
            const float f1 = FPU_SUB_S(FPU_MUL_S(e2, a0), FPU_MUL_S(e0, a2));
            g.stf(f + 8, f2);
            g.stf(f, f0);
            g.stf(f + 4, f1);
            // e and axis x e, turned 45 degrees: (e + f) / sqrt 2 and (e - f) / sqrt 2
            g.stf(t1, FPU_MUL_S(FPU_ADD_S(e0, f0), halfRoot2));
            g.stf(t1 + 4, FPU_MUL_S(FPU_ADD_S(e1, f1), halfRoot2));
            g.stf(t1 + 8, FPU_MUL_S(FPU_ADD_S(e2, f2), halfRoot2));
            g.stf(t2, FPU_MUL_S(FPU_SUB_S(e0, f0), halfRoot2));
            g.stf(t2 + 4, FPU_MUL_S(FPU_SUB_S(e1, f1), halfRoot2));
            g.stf(t2 + 8, FPU_MUL_S(FPU_SUB_S(e2, f2), halfRoot2));
        }
        if (flags & 2)
        {
            g.st32(at(0x48), g.ld32(surface + 0x28));
            g.st32(at(0x5C), g.ld32(surface + 0x24));
        }
        else
        {
            g.st32(at(0x48), 0);
            g.stf(at(0x5C), FPU_MUL_S(FPU_MUL_S(g.ldf(joint + 0xC4), softness), halfRoot2));
        }
        if (flags & 0x10)
            g.stf(at(0x5C), FPU_MUL_S(FPU_MUL_S(g.ldf(surface + 0x1C), softness), halfRoot2));
        g.stf(at(0x58), FPU_NEG_S(g.ldf(at(0x5C))));
        const bool moving = setCC(ctx, FPU_C_LT_S(tiny, normalSq));
        if (moving)
            g.stf(at(0x44), dotD(t1));
        angular(t1);
        addRow();
        if (flags & 2)
        {
            g.st32(at(0x48), g.ld32(surface + 0x30));
            g.st32(at(0x5C), g.ld32(surface + 0x2C));
            g.stf(at(0x58), FPU_NEG_S(g.ldf(surface + 0x2C)));
        }
        if (setCC(ctx, FPU_C_LT_S(tiny, normalSq)))
            g.stf(at(0x44), dotD(t2));
        angular(t2);
        addRow();
    }
    call(rdram, ctx, runtime, 0x2B93E0u, {solver});
    retVoid(ctx);
}
