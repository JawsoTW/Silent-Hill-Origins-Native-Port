// 0x126FB8 Scaled1A0AB8(obj): x = 0x102540(obj) when obj->+0x2A4 is set, else 0x102530(obj) (their float
// result); 0x1A0AB8(obj + 0x320, f12 = x); f0 = its float result times obj->+0xF5C (float)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x126FB8, Scaled1A0AB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x2A4) != 0)
        call(rdram, ctx, runtime, 0x102540u); // obj (a0) as it came
    else
        call(rdram, ctx, runtime, 0x102530u, {obj});
    ctx->f[12] = ctx->f[0];
    call(rdram, ctx, runtime, 0x1A0AB8u, {obj + 0x320});
    ctx->f[0] = FPU_MUL_S(ctx->f[0], g.ldf(obj + 0xF5C));
    retVoid(ctx);
}
