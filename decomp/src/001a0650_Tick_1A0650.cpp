// 0x1A0650 Tick_1A0650(obj, dt f12): obj+0x810 += dt and obj+0x814 = dt; when obj+0x81C < obj+0x820 the 32 flags at
// obj+0x850 that are 1 become 0, and when obj+0x828 < obj+0x82C those that are 2 do.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A0650, Tick_1A0650, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const float t = FPU_ADD_S(g.ldf(obj + 0x810u), dt);
    g.stf(obj + 0x814u, dt);
    const bool clear1 = FPU_C_OLT_S(g.ldf(obj + 0x81Cu), g.ldf(obj + 0x820u));
    g.stf(obj + 0x810u, t);
    auto clearFlags = [&](int8_t which)
    {
        for (uint32_t i = 0; i < 32; ++i)
            if (static_cast<int8_t>(g.ld8(obj + 0x850u + i)) == which)
                g.st8(obj + 0x850u + i, 0);
        setReg(ctx, 2, 0);
    };
    if (clear1)
        clearFlags(1);
    const float a = g.ldf(obj + 0x828u), b = g.ldf(obj + 0x82Cu);
    ctx->f[1] = a;
    ctx->f[0] = b;
    ctx->f[2] = g.ldf(obj + 0x81Cu);
    if (FPU_C_OLT_S(a, b))
        clearFlags(2);
    retVoid(ctx);
}
