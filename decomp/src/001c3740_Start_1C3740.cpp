// 0x1C3740 Start_1C3740(obj): +0x20 = 0; 0x10D908(the word at 0x3382F0, 0, 1, 1); the floats at +0x834 / +0x848
// go to +4 of the objects at +0x818 / +0x81C; then 0x1806F0 with the registers as 0x10D908 left them.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3740, Start_1C3740, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u);
    g.st32(obj + 0x20u, 0);
    call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0u, 1u, 1u});
    const uint32_t first = g.ld32(obj + 0x818u);
    setReg(ctx, 3, first);
    ctx->f[0] = g.ldf(obj + 0x834u);
    g.stf(first + 4u, ctx->f[0]);
    ctx->f[1] = g.ldf(obj + 0x848u);
    const uint32_t second = g.ld32(obj + 0x81Cu);
    setReg(ctx, 2, second);
    g.stf(second + 4u, ctx->f[1]);
    call(rdram, ctx, runtime, 0x1806F0u, {});
    retVoid(ctx);
}
