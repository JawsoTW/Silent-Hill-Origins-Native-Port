// 0x10E760 SetVolumeAll_10E760(obj, all): for each of the 0x40 voices (0x2C bytes from obj + 0x20) with a sound +4
// (and, unless all is 0, whose sound has +0x28 = 0): f12 = obj->+0x10 (float) times func_10ECA8 (0x10ECA8)(obj,
// sound->+4)'s float times the voice's +0x20 (float), and func_10BB88 (0x10BB88)(voice, f12); returns 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x10E760, SetVolumeAll_10E760, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), all = arg(ctx, 1);
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + 0x2C * i, sound = g.ld32(voice + 4);
        if (sound == 0 || (all != 0 && g.ld32(sound + 0x28) != 0))
            continue;
        call(rdram, ctx, runtime, 0x10ECA8u, {obj, g.ld32(sound + 4)});
        ctx->f[12] = g.ldf(obj + 0x10);
        ctx->f[1] = g.ldf(voice + 0x20);
        ctx->f[12] = FPU_MUL_S(ctx->f[12], ctx->f[0]);
        ctx->f[12] = FPU_MUL_S(ctx->f[12], ctx->f[1]);
        call(rdram, ctx, runtime, 0x10BB88u, {voice});
    }
    ret(ctx, 0);
}
