// 0x1C41A0 Init_1C41A0(obj, ...): runs 0x1B5D10 with the same arguments; +0x2E4 = 0x1B25F0(+0x44's, +0x2E0's);
// 0x1C4348(obj); 0x1C43E8(obj, float +0x2D0); keeps the start values (float +0x2D4 = +0x2D0, word +0x2DC = +0x2D8);
// with nothing at +0x2E8, 0x10E440(the word at 0x3382F0, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C41A0, Init_1C41A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1B5D10u, {});
    g.st32(obj + 0x2E4u, call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x2E0u)}));
    call(rdram, ctx, runtime, 0x1C4348u, {obj});
    ctx->f[12] = g.ldf(obj + 0x2D0u);
    call(rdram, ctx, runtime, 0x1C43E8u, {obj});
    ctx->f[0] = g.ldf(obj + 0x2D0u);
    const uint32_t start = g.ld32(obj + 0x2D8u);
    const uint32_t other = g.ld32(obj + 0x2E8u);
    setReg(ctx, 2, start);
    setReg(ctx, 3, other);
    g.stf(obj + 0x2D4u, ctx->f[0]);
    g.st32(obj + 0x2DCu, start);
    if (other == 0)
        call(rdram, ctx, runtime, 0x10E440u, {g.ld32(0x3382F0u), 0u});
    retVoid(ctx);
}
