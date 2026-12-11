// 0x1BEAF8 SetIcon_1BEAF8(obj, name, x f12, y f13, x2 f14, y2 f15): obj+0x38 = name, its resource loaded once
// (0x1B44D0) into +0x3C (+0x40 = its first word); the rectangle {x, y + 9, x2, y2 - 12} at obj+0 and +0x14 = +0x18 = 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1BEAF8, SetIcon_1BEAF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const float x = ctx->f[12], y = ctx->f[13], x2 = ctx->f[14], y2 = ctx->f[15];
    g.st32(obj + 0x38u, name);
    if (reg64(ctx, 5) != 0)
    {
        setReg(ctx, 2, g.ld32(obj + 0x3Cu));
        if (g.ld32(obj + 0x3Cu) == 0)
        {
            const uint32_t res = call(rdram, ctx, runtime, 0x1B44D0u, {name});
            g.st32(obj + 0x3Cu, res);
            setReg(ctx, 3, g.ld32(res));
            g.st32(obj + 0x40u, g.ld32(res));
        }
    }
    ctx->f[0] = FPU_ADD_S(y, 9.0f);
    ctx->f[1] = FPU_SUB_S(y2, 12.0f);
    g.stf(obj, x);
    g.stf(obj + 8u, x2);
    g.st32(obj + 0x18u, 0);
    g.stf(obj + 4u, ctx->f[0]);
    g.stf(obj + 0xCu, ctx->f[1]);
    g.st32(obj + 0x14u, 0);
    retVoid(ctx);
}
