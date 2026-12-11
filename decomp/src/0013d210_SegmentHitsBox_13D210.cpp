// 0x13D210 SegmentHitsBox_13D210(box, from, to): both points are taken into the box's space (func_24EBA8
// (0x24EBA8) with the matrix +0x100); for each axis x, y, z that the segment crosses (the two coordinates differ in
// sign), the crossing point's other two coordinates, squared, are tested against the squared half sizes +0x154 /
// +0x158 /
// +0x15C. Returns 1 when one lies inside, else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13D210, SegmentHitsBox_13D210, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2);
    const Frame frame(ctx, 0x70);
    const uint32_t p = frame.at(0), q = frame.at(0x10), hit = frame.at(0x20);
    call(rdram, ctx, runtime, 0x24EBA8u, {p, from, box + 0x100});
    call(rdram, ctx, runtime, 0x24EBA8u, {q, to, box + 0x100});
    // the crossing of plane a = 0; true when the point lies within the half sizes on axes b and c
    auto crosses = [&](uint32_t a, uint32_t b, uint32_t c) {
        ctx->f[2] = g.ldf(p + 4 * a);
        ctx->f[4] = g.ldf(q + 4 * a);
        ctx->f[1] = 0.0f;
        ctx->f[0] = FPU_MUL_S(ctx->f[2], ctx->f[4]);
        ctx->f[5] = g.ldf(p + 4 * b);
        if (!setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
            return false;
        ctx->f[4] = FPU_SUB_S(ctx->f[4], ctx->f[2]);
        ctx->f[2] = FPU_NEG_S(ctx->f[2]);
        ctx->f[3] = g.ldf(p + 4 * c);
        ctx->f[0] = FPU_SUB_S(g.ldf(q + 4 * b), ctx->f[5]);
        if (ctx->f[4] == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        ctx->f[2] = FPU_DIV_S(ctx->f[2], ctx->f[4]);
        ctx->f[6] = g.ldf(box + 0x154 + 4 * b);
        ctx->f[1] = FPU_SUB_S(g.ldf(q + 4 * c), ctx->f[3]);
        ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[2]);
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
        ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[5]);
        ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[3]);
        ctx->f[2] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
        g.stf(hit + 4 * b, ctx->f[0]);
        g.stf(hit + 4 * c, ctx->f[1]);
        if (!setCC(ctx, FPU_C_OLT_S(ctx->f[2], ctx->f[6])))
            return false;
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
        ctx->f[0] = g.ldf(box + 0x154 + 4 * c);
        return setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[0]));
    };
    ret(ctx, crosses(0, 1, 2) || crosses(1, 0, 2) || crosses(2, 0, 1) ? 1 : 0);
}
