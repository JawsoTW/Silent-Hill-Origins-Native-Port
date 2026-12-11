// 0x1C14E8 SetScaled_1C14E8(obj, value f12): unless +0x308 or +0x310 is set, calls 0x1C15A8(obj, value * 300.0 * the
// float at +4 of what 0x1D8030() returns). f20 is saved and restored as the game does.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C14E8, SetScaled_1C14E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t busy = g.ld32(obj + 0x308u);
    if (busy == 0)
        busy = g.ld32(obj + 0x310u);
    if (busy != 0)
    {
        ret(ctx, busy);
        return;
    }
    const float savedF20 = ctx->f[20];
    setReg(ctx, 1, 0x43960000u);
    ctx->f[20] = FPU_MUL_S(ctx->f[12], asFloat(0x43960000u)); // 300.0
    const uint32_t info = call(rdram, ctx, runtime, 0x1D8030u, {});
    ctx->f[12] = FPU_MUL_S(ctx->f[20], g.ldf(info + 4u));
    call(rdram, ctx, runtime, 0x1C15A8u, {obj});
    ctx->f[20] = savedF20;
    retVoid(ctx);
}
