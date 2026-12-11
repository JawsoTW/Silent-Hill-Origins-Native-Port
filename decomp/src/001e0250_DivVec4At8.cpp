// 0x1E0250 DivVec4At8(v, d): the 4 floats at +8..+0x14 of v are divided by those of d (+0x14 first, then +8, +0xC,
// +0x10; v's values are all read first). f0 = d+0x10, f1-f4 = the quotients for +0x14, +8, +0xC, +0x10.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E0250, DivVec4At8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0), d = arg(ctx, 1);
    const float dw = g.ldf(d + 0x14u);
    const float vw = g.ldf(v + 0x14u);
    const float vx = g.ldf(v + 8u);
    const float w = FPU_DIV_S(vw, dw);
    const float vy = g.ldf(v + 0xCu);
    const float vz = g.ldf(v + 0x10u);
    g.stf(v + 0x14u, w);
    const float x = FPU_DIV_S(vx, g.ldf(d + 8u));
    g.stf(v + 8u, x);
    const float y = FPU_DIV_S(vy, g.ldf(d + 0xCu));
    g.stf(v + 0xCu, y);
    const float dz = g.ldf(d + 0x10u);
    const float z = FPU_DIV_S(vz, dz);
    g.stf(v + 0x10u, z);
    ctx->f[0] = dz;
    ctx->f[1] = w;
    ctx->f[2] = x;
    ctx->f[3] = y;
    ctx->f[4] = z;
    retVoid(ctx);
}
