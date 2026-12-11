// 0x111B18 SetFov_111B18(obj, f12): func_26C680 (0x26C680)(obj, f12 = half the angle f12 in radians); then
// +0x58 = the angle and +0x54 = that call's float result.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x111B18, SetFov_111B18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float angle = ctx->f[12];
    ctx->f[0] = FPU_MUL_S(angle, 0.5f);
    ctx->f[12] = FPU_MUL_S(ctx->f[0], asFloat(0x3C8EFA35u)); // pi / 180
    const uint32_t v0 = call(rdram, ctx, runtime, 0x26C680u, {obj});
    g.stf(obj + 0x58, angle);
    g.stf(obj + 0x54, ctx->f[0]);
    ret(ctx, v0);
}
