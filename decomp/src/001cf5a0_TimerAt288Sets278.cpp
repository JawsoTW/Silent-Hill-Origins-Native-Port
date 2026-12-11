// 0x1CF5A0 TimerAt288Sets278(obj, step): while the flag at obj+0x27C is set, the float timer at obj+0x288 += step+4
// (float); once it reaches 1.0, obj+0x278 = 1, the flag is cleared and 0x1AFB78(word at obj+0x44, 1, 1). Returns the
// flag (0 when clear) or, when it fired, what 0x1AFB78 returned (f0 = step+4).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1CF5A0, TimerAt288Sets278, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 3, obj);
    const uint32_t flag = g.ld32(obj + 0x27Cu);
    setReg(ctx, 2, flag);
    if (flag == 0)
    {
        retVoid(ctx);
        return;
    }
    const float step = g.ldf(arg(ctx, 1) + 4u);
    const float t = FPU_ADD_S(g.ldf(obj + 0x288u), step);
    ctx->f[0] = step;
    ctx->f[1] = t;
    ctx->f[2] = 1.0f;
    const bool fire = setCC(ctx, FPU_C_LE_S(1.0f, t));
    g.stf(obj + 0x288u, t);
    if (fire)
    {
        const uint32_t target = g.ld32(obj + 0x44u);
        g.st32(obj + 0x278u, 1);
        g.st32(obj + 0x27Cu, 0);
        call(rdram, ctx, runtime, 0x1AFB78u, {target, 1u, 1u});
    }
    retVoid(ctx);
}
