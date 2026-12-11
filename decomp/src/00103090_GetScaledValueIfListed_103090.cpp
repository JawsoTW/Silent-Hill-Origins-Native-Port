// 0x103090 GetScaledValueIfListed_103090(out, obj): when obj is in the list *0x338280's +8 (nodes: +0 the
// object, +4 the next), writes obj's +0x1C0 x +0x300 to out. Returns obj when listed, else 0.PS2RECOMP-QUIRK: float
// results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x103090, GetScaledValueIfListed_103090, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1);
    uint32_t node = g.ld32(g.ld32(0x338280u) + 8);
    bool found = false;
    while (node != 0)
    {
        if (g.ld32(node) == obj)
        {
            found = true;
            break;
        }
        node = g.ld32(node + 4);
    }
    setReg(ctx, 3, node);
    if (!found || obj == 0) // (a node holding 0 counts as not listed)
    {
        ret(ctx, 0);
        return;
    }
    const float scale = g.ldf(obj + 0x300);
    ctx->f[1] = scale;
    ctx->f[0] = FPU_MUL_S(g.ldf(obj + 0x1C0), scale);
    g.stf(out, ctx->f[0]);
    ret(ctx, obj);
}
