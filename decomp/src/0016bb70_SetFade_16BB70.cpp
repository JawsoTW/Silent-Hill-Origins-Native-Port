// 0x16BB70 SetFade_16BB70(obj, on): +0x6C = on, +0x68 = 1; on: func_1EFC50 (0x1EFC50)(the fader at the word 0x6B4120,
// 0, 0, 1, 0, 1 / obj->+0x7C); off: ResetState1C (0x1EFC08)(fader), then func_1EFD78 (0x1EFD78)(fader, 0, 1, 0, 1 /
// obj->+0x78)
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x16BB70, SetFade_16BB70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    g.st32(obj + 0x6C, static_cast<uint32_t>(on));
    g.st32(obj + 0x68, 1);
    if (on != 0)
    {
        ctx->f[0] = 1.0f;
        ctx->f[12] = div_s(1.0f, g.ldf(obj + 0x7C));
        call(rdram, ctx, runtime, 0x1EFC50u, {g.ld32(0x6B4120u), 0, 0, 1, 0});
        return retVoid(ctx);
    }
    call(rdram, ctx, runtime, 0x1EFC08u, {g.ld32(0x6B4120u)});
    const float time = g.ldf(obj + 0x78);
    ctx->f[0] = time;
    ctx->f[12] = div_s(1.0f, time);
    call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(0x6B4120u), 0, 1, 0});
    retVoid(ctx);
}
