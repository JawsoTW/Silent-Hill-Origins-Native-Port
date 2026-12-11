// 0x10FC90 Close_10FC90(obj): when h = obj->+0x54 is set: func_2E1E70 (0x2E1E70)(h, 0), h->+0x58 = 0, when
// h->+0x48 is set func_2D9D48 (0x2D9D48)(it, 5, 1) with the float at h->+0x58, then func_1D97A8 (0x1D97A8)(h) and
// obj->+0x54 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10FC90, Close_10FC90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x54) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(obj + 0x54), 0});
    const uint32_t h = g.ld32(obj + 0x54);
    g.st32(h + 0x58, 0);
    const uint32_t inner = g.ld32(g.ld32(obj + 0x54) + 0x48);
    setReg(ctx, 5, 5);
    if (inner != 0)
    {
        ctx->f[12] = g.ldf(h + 0x58);
        call(rdram, ctx, runtime, 0x2D9D48u, {inner, 5, 1});
    }
    call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(obj + 0x54)});
    g.st32(obj + 0x54, 0);
    retVoid(ctx);
}
