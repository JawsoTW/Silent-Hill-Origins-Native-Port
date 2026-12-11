// 0x136EE8 FacingWithin192C(obj, a, b, f12): 1 when f12 == 0.0 (f0 = 0.0); else normalizes a and b
// (0x24EAF0(a, a), 0x24EAF0(b, b); a1 for the first as it came) and returns 1 when their 2D dot product (in f0)
// is below obj->+0x192C (float), else 0
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x136EE8, FacingWithin192C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    if (setCC(ctx, FPU_C_EQ_S(farg(ctx, 0), 0.0f)))
    {
        ctx->f[0] = 0.0f;
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x24EAF0u, {a});
    call(rdram, ctx, runtime, 0x24EAF0u, {b, b});
    const float y = FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4));
    const float x = FPU_MUL_S(g.ldf(a), g.ldf(b));
    const float d = FPU_ADD_S(x, y);
    ctx->f[0] = d;
    ret(ctx, setCC(ctx, FPU_C_LT_S(d, g.ldf(obj + 0x192C))) ? 1u : 0u);
}
