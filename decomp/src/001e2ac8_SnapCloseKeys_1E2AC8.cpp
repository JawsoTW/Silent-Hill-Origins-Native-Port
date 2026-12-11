// 0x1E2AC8 SnapCloseKeys_1E2AC8(set): set +4 items of size *(set +0)+8 at set +0x10, each with a pointer at +0 to its
// previous key and a time at +4. For every item with time t > 0 whose previous key's time p is just before it
// (0 < t - p <= 0.002), every item with a time in (p, t] is moved back to p. The count +4 is re-read each step.
// Returns 0 once the loop ran (the last count compare), else v0 as it was.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E2AC8, SnapCloseKeys_1E2AC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    const float snapGap = asFloat(0x3B03126Fu); // 0.002
    auto item = [&](int32_t i) { return g.ld32(set + 0x10u) + static_cast<uint32_t>(i * static_cast<int32_t>(g.ld32(g.ld32(set) + 8u))); };
    auto count = [&]() { return static_cast<int32_t>(g.ld32(set + 4u)); };
    int32_t n = count();
    if (n <= 0)
    {
        retVoid(ctx);
        return;
    }
    float f0 = ctx->f[0];
    for (int32_t i = 0; i < n; n = count())
    {
        const uint32_t it = item(i);
        const float t = g.ldf(it + 4u);
        ++i;
        if (!setCC(ctx, FPU_C_LT_S(0.0f, t)))
            continue;
        const float p = g.ldf(g.ld32(it) + 4u);
        const float d = FPU_SUB_S(t, p);
        f0 = d;
        if (!setCC(ctx, FPU_C_LT_S(0.0f, d)) || !setCC(ctx, FPU_C_LE_S(d, snapGap)))
            continue;
        if (n <= 0)
            continue;
        for (int32_t j = 0; j < count(); ++j)
        {
            const uint32_t other = item(j);
            const float v = g.ldf(other + 4u);
            f0 = v;
            if (setCC(ctx, FPU_C_LT_S(p, v)) && setCC(ctx, FPU_C_LE_S(v, t)))
                g.stf(other + 4u, p);
        }
    }
    ctx->f[0] = f0;
    ret(ctx, 0);
}
