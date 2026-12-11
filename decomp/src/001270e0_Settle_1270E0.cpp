// 0x1270E0 Settle_1270E0(obj): func_102530 (0x102530)(obj); when its float result is 0.3 or less,
// Forward_102598 (0x102598)(obj), else Forward_1025B8 (0x1025B8)(obj); then func_1024F8 (0x1024F8)(obj), +0x2AC = 1;
// returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1270E0, Settle_1270E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x102530u);
    ctx->f[12] = asFloat(0x3E99999Au); // 0.3f
    if (setCC(ctx, ctx->f[0] <= ctx->f[12]))
        call(rdram, ctx, runtime, 0x102598u, {obj});
    else
        call(rdram, ctx, runtime, 0x1025B8u, {obj});
    call(rdram, ctx, runtime, 0x1024F8u, {obj});
    g.st32(obj + 0x2AC, 1);
    ret(ctx, 1);
}
