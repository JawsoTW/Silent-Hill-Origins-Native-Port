// 0x149500 FlushQueue_149500(f12): the float timer *0x3384D4 += f12; each time it passes 0.01 it loses 0.01 and,
// when the scene *0x33870C has a view +0xC whose +0x7C list has a first word, the queue *0x3384D0 is emptied: each
// entry
// (next at +0) goes to func_178C58 (0x178C58)(view, +4, +8, +0xC, +0x10) and is freed (func_2022E0 (0x2022E0)), with
// its +0x10 freed first when +0x10 and +0x14 are set. v0 is left as it came when the timer is not due.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x149500, FlushQueue_149500, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ctx->f[1] = asFloat(0x3C23D70Au); // 0.01
    ctx->f[0] = FPU_ADD_S(g.ldf(0x3384D4u), ctx->f[12]);
    const bool due = setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[0]));
    g.stf(0x3384D4u, ctx->f[0]);
    if (!due)
    {
        retVoid(ctx);
        return;
    }
    ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[1]);
    g.stf(0x3384D4u, ctx->f[0]);
    if (g.ld32(0x3384D0u) == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    const uint32_t view = g.ld32(g.ld32(0x33870Cu) + 0xC);
    if (view == 0 || g.ld32(view + 0x7C) == 0 || g.ld32(g.ld32(view + 0x7C)) == 0 || g.ld32(0x3384D0u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    do
    {
        const uint32_t e = g.ld32(0x3384D0u);
        g.st32(0x3384D0u, g.ld32(e));
        const uint32_t now = g.ld32(g.ld32(0x33870Cu) + 0xC);
        call(rdram, ctx, runtime, 0x178C58u, {now, g.ld32(e + 4), g.ld32(e + 8), g.ld32(e + 0xC), g.ld32(e + 0x10)});
        if (g.ld32(e + 0x10) != 0 && g.ld32(e + 0x14) != 0)
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(e + 0x10)});
        call(rdram, ctx, runtime, 0x2022E0u, {e});
    } while (g.ld32(0x3384D0u) != 0);
    ret(ctx, 0);
}
