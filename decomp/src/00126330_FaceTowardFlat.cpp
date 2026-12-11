// 0x126330 FaceTowardFlat(obj, target): obj->+0xC80 = 1; with a target (all 64 bits): d = target -
// GetPart40 (0x13C330)(obj) (called for each of x, y, z) on its stack, d.y = 0, d scaled by 1 / sqrt(Dot3
// (0x1190B0)(d,
// d)) when that is above 0, then SetVectorE70 (0x126850)(obj, &d) and returns what that returns; else returns 1
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x126330, FaceTowardFlat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), target = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4);
    g.st32(obj + 0xC80, 1);
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 1);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t d = frame.at(0);
    for (uint32_t k = 0; k < 12; k += 4)
    {
        setReg64(ctx, 4, objWhole);
        const uint32_t part = call(rdram, ctx, runtime, 0x13C330u);
        g.stf(d + k, FPU_SUB_S(g.ldf(target + k), g.ldf(part + k)));
    }
    g.st32(d + 4, 0);
    call(rdram, ctx, runtime, 0x1190B0u, {d, d});
    const float len = FPU_SQRT_S(ctx->f[0]);
    float scale = len;
    if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
        scale = FPU_DIV_S(1.0f, len);
    const float x = FPU_MUL_S(g.ldf(d + 0), scale);
    const float y = FPU_MUL_S(g.ldf(d + 4), scale);
    const float z = FPU_MUL_S(g.ldf(d + 8), scale);
    g.stf(d + 0, x);
    g.stf(d + 4, y);
    g.stf(d + 8, z);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x126850u, {obj, d});
    retVoid(ctx);
}
