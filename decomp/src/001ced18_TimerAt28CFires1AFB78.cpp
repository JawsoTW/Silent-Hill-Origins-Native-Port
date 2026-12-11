// 0x1CED18 TimerAt28CFires1AFB78(obj, step): while the flag at obj+0x288 is set, the float timer at obj+0x28C += step+4
// (float); once it reaches 1.3 (0x3FA66666), 0x1AFB78(word at obj+0x44, 1, 1) and the flag is cleared. Returns the flag
// (0 when clear) or, when it fired, what 0x1AFB78 returned (f0 = step+4).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1CED18, TimerAt28CFires1AFB78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flag = g.ld32(obj + 0x288u);
    setReg(ctx, 2, flag);
    if (flag == 0)
    {
        retVoid(ctx);
        return;
    }
    const float step = g.ldf(arg(ctx, 1) + 4u);
    const float limit = asFloat(0x3FA66666u);
    const float t = FPU_ADD_S(g.ldf(obj + 0x28Cu), step);
    ctx->f[0] = step;
    ctx->f[1] = t;
    ctx->f[2] = limit;
    const bool fire = setCC(ctx, FPU_C_LE_S(limit, t));
    g.stf(obj + 0x28Cu, t);
    if (fire)
    {
        call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
        g.st32(obj + 0x288u, 0);
    }
    retVoid(ctx);
}
