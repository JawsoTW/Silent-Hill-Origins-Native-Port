// 0x1C8698 CheckRange_1B4078(obj): obj+0x270 = (0x1B4078(obj+0x284, obj+0x288, f13..f16 = floats at 0x339910,
// 0x6F86B4, 0x339918, 0x339914) != 0); when 0: obj+0x280 = 0, obj+0x26C = 1, obj+0x278 = 0. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C8698, CheckRange_1B4078, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    ctx->f[15] = g.ldf(0x339918u);
    ctx->f[13] = g.ldf(0x339910u);
    ctx->f[14] = g.ldf(0x6F86B4u);
    ctx->f[16] = g.ldf(0x339914u);
    setReg(ctx, 4, o + 0x284u);
    setReg(ctx, 5, o + 0x288u);
    setReg(ctx, 6, 0x340000u);
    call(rdram, ctx, runtime, 0x1B4078u);
    const uint32_t r = reg64(ctx, 2) != 0 ? 1u : 0u;
    g.st32(o + 0x270u, r);
    if (r == 0)
    {
        g.st32(o + 0x280u, 0);
        g.st32(o + 0x26Cu, 1);
        g.st32(o + 0x278u, 0);
    }
    ret(ctx, 1);
}
