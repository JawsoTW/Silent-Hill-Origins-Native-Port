// 0x161948 SumOverList338650(x f12): walks the list at the word 0x338650 (next at +0x6C) and adds up
// func_160ED0 (0x160ED0)(node, x) for every node; f0 = the sum (0 for an empty list)
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x161948, SumOverList338650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const float x = farg(ctx, 0);
    float sum = 0.0f;
    setReg(ctx, 2, 0x340000u);
    for (uint32_t node = g.ld32(0x338650u); node != 0;)
    {
        ctx->f[12] = x;
        call(rdram, ctx, runtime, 0x160ED0u, {node});
        node = g.ld32(node + 0x6C);
        sum = add_s(sum, ctx->f[0]);
    }
    ctx->f[0] = sum;
    retVoid(ctx);
}
