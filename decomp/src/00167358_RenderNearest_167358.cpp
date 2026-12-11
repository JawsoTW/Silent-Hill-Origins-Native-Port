// 0x167358 RenderNearest_167358(): when the player (word 0x33870C) has +0x28 and func_1D8800 (0x1D8800)(it) is set,
// the list at the word 0x338670 (next at +0x6C) is searched for the entry with the biggest float +0x10 above 0.07;
// that one is drawn (RenderClumpToCamera_1673F0 (0x1673F0)(it)) and its +0x10 cleared
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x167358, RenderNearest_167358, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t thing = g.ld32(g.ld32(0x33870Cu) + 0x28);
    if (thing == 0)
        return ret(ctx, 0x340000u);
    call(rdram, ctx, runtime, 0x1D8800u, {thing});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0x340000u);
    float best = asFloat(0x3D8F5C29u); // 0.07
    uint32_t pick = 0;
    for (uint32_t e = g.ld32(0x338670u); e != 0; e = g.ld32(e + 0x6C))
    {
        const float value = g.ldf(e + 0x10);
        ctx->f[0] = value;
        if (setCC(ctx, lt_s(best, value)))
        {
            best = value;
            pick = e;
        }
    }
    ctx->f[1] = best;
    setReg(ctx, 2, 0);
    if (pick == 0)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x1673F0u, {pick});
    g.st32(pick + 0x10, 0);
    retVoid(ctx);
}
