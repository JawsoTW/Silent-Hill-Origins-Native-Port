// 0x1993F0 SetValue_1993F0(obj, x): r = func_2AD8A0 (0x2AD8A0)(obj->+0xC->+4), func_2B2AF8 (0x2B2AF8)(r, x),
// func_2AEEA8 (0x2AEEA8)(r)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1993F0, SetValue_1993F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float x = farg(ctx, 0);
    const uint32_t r = call(rdram, ctx, runtime, 0x2AD8A0u, {g.ld32(g.ld32(arg(ctx, 0) + 0xC) + 4)});
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x2B2AF8u, {r});
    call(rdram, ctx, runtime, 0x2AEEA8u, {r});
    retVoid(ctx);
}
