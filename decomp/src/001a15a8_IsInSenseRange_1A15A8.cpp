// 0x1A15A8 IsInSenseRange_1A15A8(self, sense, from, facing, to, useScale): 1 when to is within the sense's range
// of from. The range is self +0x12B0 + 4 x sense when the way to it (normalized by Dot3) meets facing at a dot below
// +0x1298 + 4 x sense, else +0x12A4 + 4 x sense, times +0x12C8 when useScale; to closer than that (squared distances
// compared) or practically at from (squared distance below 2^-23) gives 1, else 0. f0 is left as the game leaves
// it.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A15A8, IsInSenseRange_1A15A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), sense = arg(ctx, 1), from = arg(ctx, 2), facing = arg(ctx, 3);
    const uint32_t to = arg(ctx, 4), useScale = arg(ctx, 5);
    const Frame frame(ctx, 0x90);
    const uint32_t way = frame.at(0), gap = frame.at(0x10);
    g.stf(gap + 8, FPU_SUB_S(g.ldf(to + 8), g.ldf(from + 8)));
    g.stf(gap + 4, FPU_SUB_S(g.ldf(to + 4), g.ldf(from + 4)));
    g.stf(gap, FPU_SUB_S(g.ldf(to), g.ldf(from)));
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(way + o, g.ld32(gap + o));
    const float x = g.ldf(way), y = g.ldf(way + 4), z = g.ldf(way + 8);
    const float zz = FPU_MUL_S(z, z);
    const float distSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), zz);
    if (setCC(ctx, FPU_C_LT_S(distSq, asFloat(0x34000000u)))) // 2^-23
    {
        ctx->f[0] = zz;
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x1190B0u, {way, way});
    const float len = FPU_SQRT_S(ctx->f[0]);
    const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(way + o, FPU_MUL_S(g.ldf(way + o), k));
    auto along = [&](uint32_t o) { return FPU_MUL_S(g.ldf(facing + o), g.ldf(way + o)); };
    const float dot = FPU_ADD_S(FPU_ADD_S(along(0), along(4)), along(8));
    const uint32_t at = self + 4 * sense;
    float range = setCC(ctx, FPU_C_LT_S(dot, g.ldf(at + 0x1298))) ? g.ldf(at + 0x12B0) : g.ldf(at + 0x12A4);
    if (useScale != 0)
        range = FPU_MUL_S(range, g.ldf(self + 0x12C8));
    const float rangeSq = FPU_MUL_S(range, range);
    ctx->f[0] = rangeSq;
    ret(ctx, setCC(ctx, FPU_C_LT_S(distSq, rangeSq)) ? 1 : 0);
}
