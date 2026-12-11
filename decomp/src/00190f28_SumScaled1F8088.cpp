// 0x190F28 SumScaled1F8088(obj): over the list obj->+0x30 (next at +4, item at +0): for each item with
// +0x54 == 2, adds 0x1F8088(f12 = float(item->+0x58) * item->+0x5C (float)); returns the sum
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x190F28, SumScaled1F8088, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t sum = 0;
    for (uint32_t e = g.ld32(obj + 0x30); e != 0; e = g.ld32(e + 4))
    {
        const uint32_t it = g.ld32(e);
        if (it == 0 || g.ld32(it + 0x54) != 2)
            continue;
        const float n = FPU_CVT_S_W(static_cast<int32_t>(g.ld32(it + 0x58)));
        ctx->f[12] = FPU_MUL_S(n, g.ldf(it + 0x5C));
        sum += call(rdram, ctx, runtime, 0x1F8088u);
    }
    ret(ctx, sum);
}
