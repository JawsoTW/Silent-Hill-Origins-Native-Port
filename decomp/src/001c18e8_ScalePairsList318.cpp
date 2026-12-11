// 0x1C18E8 ScalePairsList318(obj, s f12): for each node of the list at obj+0x318 ({item, next}):
// 0x1C0738(obj, item, s) (ScalePairs_1C0738).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C18E8, ScalePairsList318, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const float s = ctx->f[12];
    for (uint32_t n = g.ld32(static_cast<uint32_t>(obj) + 0x318u); n != 0; n = g.ld32(n + 4u))
    {
        setReg(ctx, 5, g.ld32(n));
        setReg64(ctx, 4, obj);
        ctx->f[12] = s;
        call(rdram, ctx, runtime, 0x1C0738u);
    }
    retVoid(ctx);
}
