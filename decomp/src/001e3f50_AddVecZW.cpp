// 0x1E3F50 AddVecZW(dst, a, b): float dst+0xC = a+0xC + b+0xC, then float dst+8 = a+8 + b+8 (f0 = the second sum,
// f1 = b+8).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E3F50, AddVecZW, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float bz = g.ldf(b + 0xCu);
    const float az = g.ldf(a + 0xCu);
    g.stf(dst + 0xCu, FPU_ADD_S(az, bz));
    const float ay = g.ldf(a + 8u);
    const float by = g.ldf(b + 8u);
    const float y = FPU_ADD_S(ay, by);
    g.stf(dst + 8u, y);
    ctx->f[0] = y;
    ctx->f[1] = by;
    retVoid(ctx);
}
