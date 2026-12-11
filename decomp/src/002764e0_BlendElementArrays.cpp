// 0x2764E0 BlendElementArrays(dst, a, b, t): for each of dst's elements (count +0x2C; element i at array + 0x4C +
// i * the array's element size +0x24) calls dst's blend function (+0x40) with the three elements and t (f12);
// returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2764E0, BlendElementArrays, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t dst = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float t = ctx->f[12];
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(dst + 0x2Cu)); ++i)
    {
        const uint32_t n = static_cast<uint32_t>(i);
        const uint32_t blend = g.ld32(dst + 0x40u);
        setReg(ctx, 11, blend);
        ctx->f[12] = t;
        call(rdram, ctx, runtime, blend,
             {dst + n * g.ld32(dst + 0x24u) + 0x4Cu, a + n * g.ld32(a + 0x24u) + 0x4Cu,
              b + n * g.ld32(b + 0x24u) + 0x4Cu});
    }
    return ret(ctx, 1);
}
