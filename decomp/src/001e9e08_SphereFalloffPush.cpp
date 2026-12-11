// 0x1E9E08 SphereFalloffPush(v, out, obj, i): t = word obj+8; i is clamped to count - 1 (count = word t+0x10) when
// negative or past the end (whole register); s = 16-byte entry i of the array at t+0x14 {?, r2, k1, k2}. If
// |v|^2 >= s.r2 returns 1; else out = v * -((s.r2 - |v|^2) * s.k2 * s.k1) and returns 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E9E08, SphereFalloffPush, ps2x_decomp::Leaf)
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
    const float f = FPU_NEG_S(FPU_MUL_S(FPU_MUL_S(FPU_SUB_S(r2, d2), k2), k1));
    g.stf(out, FPU_MUL_S(x, f));
    const float oy = FPU_MUL_S(g.ldf(v + 4u), f);
    g.stf(out + 4u, oy);
    ctx->f[0] = oy;
    g.stf(out + 8u, FPU_MUL_S(g.ldf(v + 8u), f));
    ret(ctx, 0);
}
