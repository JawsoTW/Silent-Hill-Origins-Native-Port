// 0x1EFB30 AddClamp01_1C(obj): float +0x1C += +0x10 * 10, clamped to 0..1 (>= 1 -> 1, <= 0 -> 0); then +0x10 = 0 and
// word +0x4C = 1. Returns 1; f0 is left as +0x1C before the clamp to 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1EFB30, AddClamp01_1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float speed = g.ldf(obj + 0x10u);
    const float v = FPU_ADD_S(g.ldf(obj + 0x1Cu), FPU_MUL_S(speed, 10.0f));
    g.stf(obj + 0x1Cu, v);
    if (FPU_C_OLE_S(1.0f, v))
        g.stf(obj + 0x1Cu, 1.0f);
    const float w = g.ldf(obj + 0x1Cu);
    if (FPU_C_OLE_S(w, 0.0f))
        g.stf(obj + 0x1Cu, 0.0f);
    g.stf(obj + 0x10u, 0.0f);
    g.st32(obj + 0x4Cu, 1);
    ctx->f[0] = w;
    ret(ctx, 1);
}
