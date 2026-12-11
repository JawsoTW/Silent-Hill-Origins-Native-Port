// 0x1E9EB8 SphereFalloffSide(v, out, obj, i): as 0x1E9E08 (same entry pick and test, returns 1 when |v|^2 >= r2),
// but with f = (r2 - |v|^2) * k2 * k1 it writes out = (-(v.z * f), 0, v.x * f) (out[1] first gets v.y * f, then 0;
// v.z is read after those stores). Returns 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E9EB8, SphereFalloffSide, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t t = g.ld32(arg(ctx, 2) + 8u);
    const int64_t i = static_cast<int64_t>(reg64(ctx, 7));
    uint32_t idx = arg(ctx, 3);
    if (i < 0 || static_cast<int64_t>(sext(g.ld32(t + 0x10u) - 1u)) < i)
        idx = g.ld32(t + 0x10u) - 1u;
    const float x = g.ldf(v);
    const float yy = g.ldf(v + 4u);
    const float xx = FPU_MUL_S(x, x);
    const float zz0 = g.ldf(v + 8u);
    const float y2 = FPU_MUL_S(yy, yy);
    const uint32_t e = g.ld32(t + 0x14u) + (idx << 4);
    const float z2 = FPU_MUL_S(zz0, zz0);
    const float d2 = FPU_ADD_S(FPU_ADD_S(xx, y2), z2);
    const float r2 = g.ldf(e + 4u);
    if (FPU_C_OLE_S(r2, d2))
    {
        ctx->f[0] = r2;
        return ret(ctx, 1);
    }
    const float k1 = g.ldf(e + 8u);
    const float k2 = g.ldf(e + 0xCu);
    const float f = FPU_MUL_S(FPU_MUL_S(FPU_SUB_S(r2, d2), k2), k1);
    const float ox = FPU_MUL_S(x, f);
    g.stf(out, ox);
    const float oy = FPU_MUL_S(g.ldf(v + 4u), f);
    g.stf(out + 4u, oy);
    const float z = g.ldf(v + 8u);
    g.stf(out + 8u, ox);
    g.st32(out + 4u, 0);
    g.stf(out, FPU_NEG_S(FPU_MUL_S(z, f)));
    ctx->f[0] = oy;
    ret(ctx, 0);
}
