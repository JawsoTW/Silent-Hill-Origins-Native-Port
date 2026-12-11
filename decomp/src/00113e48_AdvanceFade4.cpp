// 0x113E48 AdvanceFade4(obj, f12): t = obj->+4 + obj->+0 * f12 (floats), stored at +4; t >= 1.0: +8 = +4 =
// 1.0 (f0 = obj->+0 * f12, v0 as it came); else +8 = 0x164F28(obj, f12 = t, f13 = f14 = 0.25)'s float result
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x113E48, AdvanceFade4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float step = FPU_MUL_S(g.ldf(obj), farg(ctx, 0));
    const float t = FPU_ADD_S(g.ldf(obj + 4), step);
    const bool full = setCC(ctx, FPU_C_LE_S(1.0f, t));
    g.stf(obj + 4, t);
    if (full)
    {
        g.stf(obj + 8, 1.0f);
        g.stf(obj + 4, 1.0f);
        ctx->f[0] = step;
        retVoid(ctx);
        return;
    }
    ctx->f[12] = t;
    ctx->f[13] = 0.25f;
    ctx->f[14] = 0.25f;
    call(rdram, ctx, runtime, 0x164F28u); // obj (a0) as it came
    g.stf(obj + 8, ctx->f[0]);
    retVoid(ctx);
}
