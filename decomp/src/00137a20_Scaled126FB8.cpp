// 0x137A20 Scaled126FB8(...): f0 = 0x126FB8(the arguments as they came)'s float result times
// p->+0x5C (float) where p = (the word at 0x338B2C)->+0x6C (1.0 when p is 0); returns p
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x137A20, Scaled126FB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x126FB8u);
    const float r = ctx->f[0];
    const uint32_t p = g.ld32(g.ld32(0x338B2Cu) + 0x6C);
    const float scale = p != 0 ? g.ldf(p + 0x5C) : 1.0f;
    ctx->f[0] = FPU_MUL_S(scale, r);
    ret(ctx, p);
}
