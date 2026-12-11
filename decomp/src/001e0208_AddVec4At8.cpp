// 0x1E0208 AddVec4At8(dst, a, b): the 4 floats at +8..+0x14: dst = b + a, one at a time (f0 = a+0x14, f1 = the last
// sum).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E0208, AddVec4At8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    float av = 0.0f, sum = 0.0f;
    for (uint32_t off = 8; off <= 0x14u; off += 4)
    {
        const float bv = g.ldf(b + off);
        av = g.ldf(a + off);
        sum = FPU_ADD_S(bv, av);
        g.stf(dst + off, sum);
    }
    ctx->f[0] = av;
    ctx->f[1] = sum;
    retVoid(ctx);
}
