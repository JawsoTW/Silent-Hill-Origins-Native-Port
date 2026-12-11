// 0x15CF88 Copy40From10(dst, src): copies the 0x40 bytes at src + 0x10 to dst (any alignment), 0x20
// bytes at a time as the game does; leaves the last two 64-bit words read in v0 / v1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15CF88, Copy40From10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    uint64_t w[4] = {};
    for (uint32_t half = 0; half < 0x40; half += 0x20)
    {
        for (uint32_t i = 0; i < 4; ++i)
            w[i] = g.ldu64(src + 0x10 + half + i * 8);
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(dst + half + i * 8, w[i]);
    }
    setReg64(ctx, 3, w[1]);
    setReg64(ctx, 2, w[0]);
    retVoid(ctx);
}
