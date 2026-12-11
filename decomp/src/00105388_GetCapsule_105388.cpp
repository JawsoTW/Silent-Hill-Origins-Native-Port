// 0x105388 GetCapsule_105388(skeleton, bone, segment, out): for a bone below +4 and a segment below its count
// (+8 table, 12 bytes each: +0 count, +8 the segments, 0x80 each), out gets the segment's two end points (the points
// +0/+4 -> +0x30 turned by +0xC with func_24EBA8 (0x24EBA8)), each pulled in by the radius +0xC along the line (along
// z
// for a line shorter than 0.01), and the radius +8 at +0x20. Returns 1, or 0 when out of range.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x105388, GetCapsule_105388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t skeleton = arg(ctx, 0), bone = arg(ctx, 1), segment = arg(ctx, 2), out = arg(ctx, 3);
    const Frame frame(ctx, 0x80);
    const uint32_t d = frame.at(0x10);
    setReg(ctx, 8, bone); // t0: the game keeps the bone in t0
    uint32_t ok = static_cast<int32_t>(bone) >= 0 && bone < g.ld32(skeleton + 4) ? 1u : 0u;
    if (static_cast<int32_t>(segment) < 0)
        ok = 0;
    else
        ok &= segment < g.ld32(bone * 12 + g.ld32(skeleton + 8)) ? 1u : 0u;
    if (ok == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t seg = g.ld32(bone * 12 + g.ld32(skeleton + 8) + 8) + (segment << 7);
    setReg(ctx, 7, segment << 7); // a3: the segment offset, left in a3
    call(rdram, ctx, runtime, 0x24EBA8u, {out, g.ld32(seg + 0) + 0x30, g.ld32(skeleton + 0xC)});
    call(rdram, ctx, runtime, 0x24EBA8u, {out + 0x10, g.ld32(seg + 4) + 0x30, g.ld32(skeleton + 0xC)});
    ctx->f[0] = FPU_SUB_S(g.ldf(out + 0x10), g.ldf(out + 0));
    ctx->f[3] = FPU_SUB_S(g.ldf(out + 0x14), g.ldf(out + 4));
    ctx->f[1] = FPU_SUB_S(g.ldf(out + 0x18), g.ldf(out + 8));
    g.stf(d + 0, ctx->f[0]);
    g.stf(d + 4, ctx->f[3]);
    g.stf(d + 8, ctx->f[1]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
    ctx->f[2] = asFloat(0x38D1B717u); // 1e-4
    ctx->f[3] = FPU_MUL_S(ctx->f[3], ctx->f[3]);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[3]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[2])))
    {
        ctx->f[1] = 0.0f;
        g.stf(d + 0, ctx->f[1]);
        g.stf(d + 4, ctx->f[1]);
        ctx->f[0] = g.ldf(seg + 0xC);
    }
    else
    {
        call(rdram, ctx, runtime, 0x24EA20u, {d, d});
        ctx->f[3] = g.ldf(seg + 0xC);
        ctx->f[1] = FPU_MUL_S(g.ldf(d + 0), ctx->f[3]);
        ctx->f[2] = FPU_MUL_S(g.ldf(d + 4), ctx->f[3]);
        ctx->f[0] = FPU_MUL_S(g.ldf(d + 8), ctx->f[3]);
        g.stf(d + 0, ctx->f[1]);
        g.stf(d + 4, ctx->f[2]);
    }
    g.stf(d + 8, ctx->f[0]);
    ctx->f[3] = g.ldf(d + 0);
    ctx->f[4] = g.ldf(d + 4);
    ctx->f[5] = g.ldf(d + 8);
    ctx->f[0] = FPU_SUB_S(g.ldf(out + 0), ctx->f[3]);
    ctx->f[1] = FPU_SUB_S(g.ldf(out + 4), ctx->f[4]);
    ctx->f[2] = FPU_SUB_S(g.ldf(out + 8), ctx->f[5]);
    g.stf(out + 0, ctx->f[0]);
    g.stf(out + 4, ctx->f[1]);
    g.stf(out + 8, ctx->f[2]);
    ctx->f[0] = FPU_ADD_S(g.ldf(out + 0x10), ctx->f[3]);
    g.stf(out + 0x10, ctx->f[0]);
    ctx->f[1] = FPU_ADD_S(g.ldf(out + 0x14), ctx->f[4]);
    ctx->f[0] = FPU_ADD_S(g.ldf(out + 0x18), ctx->f[5]);
    g.stf(out + 0x14, ctx->f[1]);
    g.stf(out + 0x18, ctx->f[0]);
    ctx->f[1] = g.ldf(seg + 8);
    g.stf(out + 0x20, ctx->f[1]);
    ret(ctx, 1);
}
