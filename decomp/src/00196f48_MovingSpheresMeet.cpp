// 0x196F48 MovingSpheresMeet(a, b): spheres {centre +0, a second point +0x10, radius +0x20}: with v =
// b.centre - a.centre, u = b.+0x10 - a.+0x10 and R = a.radius + b.radius: 1 if |v|^2 < R^2; else, if u is 0, 0;
// else 0 when the closest approach along u (at t = -2(u.v) / 2|u|^2) is still beyond R, else 1 unless the quadratic
// has no root ((2u.v)^2 - 4|u|^2(|v|^2 - R^2) < 0); f0 = what the last step left there
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x196F48, MovingSpheresMeet, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const float rs = FPU_ADD_S(g.ldf(a + 0x20), g.ldf(b + 0x20));
    const float r2 = FPU_MUL_S(rs, rs);
    const float ux = FPU_SUB_S(g.ldf(b + 0x10), g.ldf(a + 0x10));
    const float uy = FPU_SUB_S(g.ldf(b + 0x14), g.ldf(a + 0x14));
    const float uz = FPU_SUB_S(g.ldf(b + 0x18), g.ldf(a + 0x18));
    const float vz = FPU_SUB_S(g.ldf(b + 8), g.ldf(a + 8));
    const float vx = FPU_SUB_S(g.ldf(b + 0), g.ldf(a + 0));
    const float vy = FPU_SUB_S(g.ldf(b + 4), g.ldf(a + 4));
    const float c = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(vx, vx), FPU_MUL_S(vy, vy)), FPU_MUL_S(vz, vz));
    const float uv = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(vx, ux), FPU_MUL_S(vy, uy)), FPU_MUL_S(vz, uz));
    const float uu = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(ux, ux), FPU_MUL_S(uy, uy)), FPU_MUL_S(uz, uz));
    const float b2 = FPU_ADD_S(uv, uv);
    ctx->f[0] = uv;
    if (setCC(ctx, FPU_C_LT_S(c, r2)))
    {
        ret(ctx, 1);
        return;
    }
    if (setCC(ctx, FPU_C_EQ_S(uu, 0.0f)))
    {
        ret(ctx, setCC(ctx, FPU_C_LT_S(c, r2)) ? 1u : 0u);
        return;
    }
    const float half = FPU_DIV_S(0.5f, uu);
    const float t = FPU_MUL_S(FPU_NEG_S(b2), half);
    const float at = FPU_ADD_S(FPU_MUL_S(FPU_ADD_S(FPU_MUL_S(uu, t), b2), t), c);
    ctx->f[0] = half;
    if (setCC(ctx, FPU_C_LT_S(r2, at)))
    {
        ret(ctx, 0);
        return;
    }
    const float k = FPU_MUL_S(FPU_MUL_S(uu, 4.0f), FPU_SUB_S(c, r2));
    ctx->f[0] = k;
    ret(ctx, setCC(ctx, FPU_C_LT_S(FPU_SUB_S(FPU_MUL_S(b2, b2), k), 0.0f)) ? 0u : 1u);
}
