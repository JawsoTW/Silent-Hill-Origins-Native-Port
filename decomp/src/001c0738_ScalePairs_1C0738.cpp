// 0x1C0738 ScalePairs_1C0738(?, p, s f12): for 4 entries 16 bytes apart (q = p + 8, p + 0x18, ...): the 8 bytes at
// q - 8 (two floats a, b) are copied to q, then q[0] = (q[0] - a) * s + a * s and q[1] = (q[1] - b) * s + b * s
// (q[0] is the copied a, so this is a * s unless a is not finite; kept as the game does it). Returns -1; f0 is left as
// the last q[1].
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C0738, ScalePairs_1C0738, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t q = arg(ctx, 1) + 8u;
    const float s = ctx->f[12];
    float f0 = 0;
    for (int k = 0; k < 4; ++k, q += 0x10u)
    {
        const uint64_t v = g.ldu64(q - 8u);
        g.stu64(q, v);
        float a, b;
        const uint32_t lo = static_cast<uint32_t>(v), hi = static_cast<uint32_t>(v >> 32);
        std::memcpy(&a, &lo, 4);
        std::memcpy(&b, &hi, 4);
        const float x = FPU_MUL_S(FPU_SUB_S(g.ldf(q), a), s);
        const float y = FPU_MUL_S(FPU_SUB_S(g.ldf(q + 4u), b), s);
        const float as = FPU_MUL_S(a, s), bs = FPU_MUL_S(b, s);
        g.stf(q, FPU_ADD_S(x, as));
        f0 = FPU_ADD_S(y, bs);
        g.stf(q + 4u, f0);
    }
    ctx->f[0] = f0;
    ret(ctx, 0xFFFFFFFFu);
}
