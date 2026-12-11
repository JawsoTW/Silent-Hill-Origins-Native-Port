// 0x1B5FB0 Update_1B5FB0(obj, info): base update 0x1AEFE0(obj, info); while +0x2B0 and +0x2B4 are set, +0x2B4 =
// 0x1B4198(obj + 0x2B8, color obj+0x250, color (obj+0x44)+0x140, obj + 0x2BC, info+4, 0.35f, 2.857f) != 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5FB0, Update_1B5FB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), info = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1AEFE0u, {obj, info});
    for (uint32_t off : {0x2B0u, 0x2B4u})
    {
        setReg(ctx, 2, g.ld32(obj + off));
        if (g.ld32(obj + off) == 0)
        {
            retVoid(ctx);
            return;
        }
    }
    const uint32_t other = g.ld32(obj + 0x44u);
    const uint32_t c1 = g.ld32(obj + 0x250u), c2 = g.ld32(other + 0x140u);
    setReg(ctx, 4, obj + 0x2B8u);
    setReg64(ctx, 5, c1); // the colors go zero-extended
    setReg64(ctx, 6, c2);
    setReg(ctx, 7, obj + 0x2BCu);
    setReg(ctx, 8, c2);
    setReg64(ctx, 3, 0xFFFFFFFFull);
    ctx->f[12] = g.ldf(info + 4u);
    ctx->f[13] = asFloat(0x3EB33333u);
    ctx->f[14] = asFloat(0x4036DB6Eu);
    call(rdram, ctx, runtime, 0x1B4198u, {});
    const uint32_t r = reg64(ctx, 2) != 0 ? 1u : 0u;
    g.st32(obj + 0x2B4u, r);
    ret(ctx, r);
}
