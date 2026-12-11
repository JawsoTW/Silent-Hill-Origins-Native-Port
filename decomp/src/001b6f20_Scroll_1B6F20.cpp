// 0x1B6F20 Scroll_1B6F20(view, dir, f12 = scale): the speed +0x14 eases up by 0.025 to 1.0 (+0x18 = 1); the step
// speed * 4.85 * 60 * the frame time (+4 of 0x1D8030()) moves the view: dir 4/5 y -/+, 6/7 x -/+, 12 y and 13 x
// back by scale * step. Then 0x1B7050(view).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B6F20, Scroll_1B6F20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0), dir = arg(ctx, 1);
    const float scale = ctx->f[12];
    g.st32(view + 0x18u, 1);
    const float speed = FPU_ADD_S(g.ldf(view + 0x14u), asFloat(0x3CCCCCCDu));
    g.stf(view + 0x14u, speed);
    if (FPU_C_OLT_S(1.0f, speed))
        g.stf(view + 0x14u, 1.0f);
    float step = FPU_MUL_S(g.ldf(view + 0x14u), asFloat(0x409B3333u));
    const uint32_t clock = call(rdram, ctx, runtime, 0x1D8030u, {});
    step = FPU_MUL_S(step, FPU_MUL_S(g.ldf(clock + 4u), 60.0f));
    switch (dir)
    {
    case 4: g.stf(view + 4u, FPU_SUB_S(g.ldf(view + 4u), step)); break;
    case 5: g.stf(view + 4u, FPU_ADD_S(g.ldf(view + 4u), step)); break;
    case 6: g.stf(view, FPU_SUB_S(g.ldf(view), step)); break;
    case 7: g.stf(view, FPU_ADD_S(g.ldf(view), step)); break;
    case 12: g.stf(view + 4u, FPU_SUB_S(g.ldf(view + 4u), FPU_MUL_S(scale, step))); break;
    case 13: g.stf(view, FPU_SUB_S(g.ldf(view), FPU_MUL_S(scale, step))); break;
    default: break;
    }
    call(rdram, ctx, runtime, 0x1B7050u, {view});
    retVoid(ctx);
}
