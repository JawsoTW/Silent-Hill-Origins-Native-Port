// 0x197250 SpheresTouch(a, b): spheres {centre x y z at +0 +4 +8, radius +0x20}: returns 1 if the
// squared distance between the centres (x*x + y*y, then + z*z) <= (a.radius + b.radius) squared, else 0; leaves the
// squared distance in f0
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x197250, SpheresTouch, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    float r = FPU_ADD_S(g.ldf(a + 0x20), g.ldf(b + 0x20));
    r = FPU_MUL_S(r, r);
    const float dz = FPU_SUB_S(g.ldf(a + 8), g.ldf(b + 8));
    const float dx = FPU_SUB_S(g.ldf(a + 0), g.ldf(b + 0));
    const float dy = FPU_SUB_S(g.ldf(a + 4), g.ldf(b + 4));
    const float d2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
    ctx->f[0] = d2;
    ret(ctx, setCC(ctx, FPU_C_LE_S(d2, r)) ? 1u : 0u);
}
