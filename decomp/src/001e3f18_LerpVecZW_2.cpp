// 0x1E3F18 LerpVecZW_2(dst, a, b, t f12): float dst+0xC = a.z + (b.z - a.z) * t, then dst+8 = a.y + (b.y - a.y) * t, with
// z at +0xC and y at +8 (f0 = the second result, f1 = a+8). The same code as 0x1E3EE0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E3F18, LerpVecZW_2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float t = ctx->f[12];
    const float az = g.ldf(a + 0xCu);
    const float bz = g.ldf(b + 0xCu);
    g.stf(dst + 0xCu, FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(bz, az), t), az));
    const float ay = g.ldf(a + 8u);
    const float by = g.ldf(b + 8u);
    const float y = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(by, ay), t), ay);
    g.stf(dst + 8u, y);
    ctx->f[0] = y;
    ctx->f[1] = ay;
    retVoid(ctx);
}
