// 0x1E3F78 DivVecZW(v, d): float v+0xC /= d+0xC, then v+8 /= d+8 (f0 = the first quotient, f2 = the second).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E3F78, DivVecZW, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0), d = arg(ctx, 1);
    const float dz = g.ldf(d + 0xCu);
    const float vz = g.ldf(v + 0xCu);
    const float vy = g.ldf(v + 8u);
    const float z = FPU_DIV_S(vz, dz);
    g.stf(v + 0xCu, z);
    const float dy = g.ldf(d + 8u);
    const float y = FPU_DIV_S(vy, dy);
    g.stf(v + 8u, y);
    ctx->f[0] = z;
    ctx->f[1] = dy;
    ctx->f[2] = y;
    retVoid(ctx);
}
