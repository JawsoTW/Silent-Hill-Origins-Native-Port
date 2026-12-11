// 0x1B9EC8 StartAnim_1B9EC8(obj, anim): when 0x224E88(anim) says the animation is there, 0x1B9930(obj, 1.0 / its
// float at +0x80) and 0x224E68(anim); then 0x1B4718(+0x270's object, +0x26C's, 0, float +0x284, 1.0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B9EC8, StartAnim_1B9EC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), anim = arg(ctx, 1);
    if (call(rdram, ctx, runtime, 0x224E88u, {anim}) != 0)
    {
        ctx->f[0] = g.ldf(anim + 0x80u);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[12] = FPU_DIV_S(asFloat(0x3F800000u), ctx->f[0]);
        call(rdram, ctx, runtime, 0x1B9930u, {obj});
        call(rdram, ctx, runtime, 0x224E68u, {anim});
    }
    ctx->f[12] = g.ldf(obj + 0x284u);
    setReg(ctx, 6, 0);
    const uint32_t target = g.ld32(obj + 0x270u);
    setReg(ctx, 1, 0x3F800000u);
    ctx->f[13] = asFloat(0x3F800000u); // 1.0
    call(rdram, ctx, runtime, 0x1B4718u, {target, g.ld32(obj + 0x26Cu)});
    retVoid(ctx);
}
