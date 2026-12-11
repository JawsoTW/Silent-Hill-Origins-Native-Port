// 0x104738 StretchLinks_104738(sys): stretches every link (a beam, a chain) between its two end objects. sys +4
// groups
// (+8, 12 bytes each: count, mask, links 0x80 apart; the one in hand kept at +0x10, the link at +0x14). A link whose
// group
// mask meets sys +0x18 first copies +0x40 to +0x64. The end points (+0 and +4, their position +0x30) go through sys
// +0xC
// (ModuleHook8_24EBA8 (0x24EBA8)) and are pushed apart by +0xC along the line (Vec3Normalize_24EA20 (0x24EA20);
// straight
// along z when they meet). The link's length (half the span, at least 0.001) goes to its model +0x5C
// (SetFloatField40_2A8BA0 (0x2A8BA0)) and its matrix (+0x10) is built round the line (side = up x line, or forward x
// line
// when the line is within about 45 degrees of up; identity when too short), placed at the middle moved by the offset
// +0x50
// (x negated) in that matrix; then ClearFlags20003_24B650 (0x24B650), CallEntryIfBitSet_2ABC18 (0x2ABC18, 0) and
// Register2AD1F8_2D6C00 (0x2D6C00) on its object +0x60.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's
// c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x104738, StretchLinks_104738, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sys = arg(ctx, 0);
    const Frame frame(ctx, 0xD0);
    const uint32_t up = frame.at(0), forward = frame.at(0x10), from = frame.at(0x20), to = frame.at(0x30);
    const uint32_t span = frame.at(0x40), push = frame.at(0x50), middle = frame.at(0x60);
    ctx->f[0] = 1.0f; // f0: left
    g.stf(forward + 8, 1.0f);
    g.st32(up + 0, 0);
    g.stf(up + 4, 1.0f);
    g.st32(up + 8, 0);
    g.st32(forward + 0, 0);
    g.st32(forward + 4, 0);
    const bool anyGroups = g.ld32(sys + 4) != 0;
    for (uint32_t group = 0; group < g.ld32(sys + 4); ++group)
    {
        g.st32(sys + 0x10, g.ld32(sys + 8) + 12 * group);
        for (uint32_t k = 0; k < g.ld32(g.ld32(sys + 0x10)); ++k)
        {
            const uint32_t grp = g.ld32(sys + 0x10);
            const uint32_t link = g.ld32(grp + 8) + k * 0x80;
            g.st32(sys + 0x14, link);
            if ((g.ld32(sys + 0x18) & g.ld32(grp + 4)) != 0)
            {
                for (uint32_t o = 0; o < 12; o += 4)
                    g.st32(link + 0x64 + o, g.ld32(link + 0x40 + o));
            }
            const uint32_t m = link + 0x10;
            call(rdram, ctx, runtime, 0x24EBA8u, {from, g.ld32(link + 0) + 0x30, g.ld32(sys + 0xC)});
            call(rdram, ctx, runtime, 0x24EBA8u, {to, g.ld32(link + 4) + 0x30, g.ld32(sys + 0xC)});
            // push the ends apart by +0xC
            const float dx = FPU_SUB_S(g.ldf(to + 0), g.ldf(from + 0));
            const float dy = FPU_SUB_S(g.ldf(to + 4), g.ldf(from + 4));
            const float dz = FPU_SUB_S(g.ldf(to + 8), g.ldf(from + 8));
            g.stf(push + 0, dx);
            g.stf(push + 4, dy);
            g.stf(push + 8, dz);
            const float lenSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
            if (setCC(ctx, FPU_C_LT_S(lenSq, asFloat(0x38D1B717u))))
            {
                g.stf(push + 4, 0.0f);
                g.stf(push + 0, 0.0f);
                g.st32(push + 8, g.ld32(link + 0xC));
            }
            else
            {
                call(rdram, ctx, runtime, 0x24EA20u, {push, push});
                const float by = g.ldf(link + 0xC);
                const float px = FPU_MUL_S(g.ldf(push + 0), by), py = FPU_MUL_S(g.ldf(push + 4), by);
                const float pz = FPU_MUL_S(g.ldf(push + 8), by);
                g.stf(push + 0, px);
                g.stf(push + 4, py);
                g.stf(push + 8, pz);
            }
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(from + o, FPU_SUB_S(g.ldf(from + o), g.ldf(push + o)));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(to + o, FPU_ADD_S(g.ldf(to + o), g.ldf(push + o)));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(span + o, FPU_SUB_S(g.ldf(to + o), g.ldf(from + o)));
            for (uint32_t o = 0; o < 12; o += 4)
                g.st32(middle + o, g.ld32(from + o));
            // half the span, from the near end: the middle
            const float hx = FPU_MUL_S(g.ldf(span + 0), 0.5f), hy = FPU_MUL_S(g.ldf(span + 4), 0.5f);
            const float hz = FPU_MUL_S(g.ldf(span + 8), 0.5f);
            g.stf(span + 0, hx);
            g.stf(span + 4, hy);
            g.stf(span + 8, hz);
            g.stf(middle + 0, FPU_ADD_S(g.ldf(middle + 0), hx));
            g.stf(middle + 4, FPU_ADD_S(g.ldf(middle + 4), hy));
            g.stf(middle + 8, FPU_ADD_S(g.ldf(middle + 8), hz));
            ctx->f[12] = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(hx, hx), FPU_MUL_S(hy, hy)), FPU_MUL_S(hz, hz)));
            if (setCC(ctx, FPU_C_LT_S(ctx->f[12], asFloat(0x3A83126Fu))))
            {
                // too short: an identity matrix
                ctx->f[12] = asFloat(0x3A83126Fu);
                call(rdram, ctx, runtime, 0x2A8BA0u, {g.ld32(link + 0x5C)});
                g.stf(m + 0x00, 1.0f);
                g.stf(m + 0x28, 1.0f);
                g.st32(m + 0x0C, g.ld32(m + 0x0C) | 0x20003u);
                g.stf(m + 0x14, 1.0f);
                for (uint32_t o : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
                    g.stf(m + o, 0.0f);
            }
            else
            {
                call(rdram, ctx, runtime, 0x2A8BA0u, {g.ld32(link + 0x5C)});
                call(rdram, ctx, runtime, 0x24EA20u, {span, span});
                const float ex = g.ldf(span + 0), ey = g.ldf(span + 4), ez = g.ldf(span + 8);
                if (setCC(ctx, FPU_C_LT_S(asFloat(0x3F333333u), FPU_ABS_S(ey))))
                {
                    // nearly upright: side = line x forward
                    const float fx = g.ldf(forward + 0), fy = g.ldf(forward + 4), fz = g.ldf(forward + 8);
                    g.stf(m + 0, FPU_SUB_S(FPU_MUL_S(ey, fz), FPU_MUL_S(ez, fy)));
                    g.stf(m + 4, FPU_SUB_S(FPU_MUL_S(ez, fx), FPU_MUL_S(ex, fz)));
                    g.stf(m + 8, FPU_SUB_S(FPU_MUL_S(ex, fy), FPU_MUL_S(ey, fx)));
                }
                else
                {
                    const float ux = g.ldf(up + 0), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
                    g.stf(m + 0, FPU_SUB_S(FPU_MUL_S(uy, ez), FPU_MUL_S(uz, ey)));
                    g.stf(m + 4, FPU_SUB_S(FPU_MUL_S(uz, ex), FPU_MUL_S(ux, ez)));
                    g.stf(m + 8, FPU_SUB_S(FPU_MUL_S(ux, ey), FPU_MUL_S(uy, ex)));
                }
                call(rdram, ctx, runtime, 0x24EA20u, {m, m});
                // up = line x side, at = the line
                const float lx = g.ldf(span + 0), ly = g.ldf(span + 4), lz = g.ldf(span + 8);
                const float sx = g.ldf(m + 0), sy = g.ldf(m + 4), sz = g.ldf(m + 8);
                g.stf(m + 0x10, FPU_SUB_S(FPU_MUL_S(ly, sz), FPU_MUL_S(lz, sy)));
                g.stf(m + 0x14, FPU_SUB_S(FPU_MUL_S(lz, sx), FPU_MUL_S(lx, sz)));
                g.stf(m + 0x18, FPU_SUB_S(FPU_MUL_S(lx, sy), FPU_MUL_S(ly, sx)));
                for (uint32_t o = 0; o < 12; o += 4)
                    g.st32(m + 0x20 + o, g.ld32(span + o));
            }
            // placed at the middle, moved by the offset +0x50 (x negated) in the matrix
            for (uint32_t row = 0; row < 3; ++row)
            {
                for (uint32_t o = 0; o < 12; o += 4)
                {
                    float by = g.ldf(link + 0x50 + 4 * row);
                    if (row == 0)
                        by = FPU_NEG_S(by);
                    g.stf(middle + o, FPU_ADD_S(g.ldf(middle + o), FPU_MUL_S(g.ldf(m + 0x10 * row + o), by)));
                }
            }
            for (uint32_t o = 0; o < 12; o += 4)
                g.st32(m + 0x30 + o, g.ld32(middle + o));
            setReg64(ctx, 5, g.ld64(middle)); // a1 / a2: left by the copy
            setReg(ctx, 6, g.ld32(middle + 8));
            call(rdram, ctx, runtime, 0x24B650u, {m});
            call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(g.ld32(sys + 0x14) + 0x60), 0});
            call(rdram, ctx, runtime, 0x2D6C00u, {g.ld32(g.ld32(sys + 0x14) + 0x60)});
        }
    }
    ret(ctx, anyGroups ? 0xCu : 0u); // v0: left (0xC from the last pass)
}
