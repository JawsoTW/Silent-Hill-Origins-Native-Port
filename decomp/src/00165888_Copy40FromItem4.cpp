// 0x165888 Copy40FromItem4(dst, src, out): out->+0x18 = 0, then copies the 0x40 bytes at (src->+4) + 0x10
// to dst (any alignment, 0x20 bytes at a time as the game does); returns src->+4
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165888, Copy40FromItem4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1), out = arg(ctx, 2);
    g.st32(out + 0x18, 0);
    const uint32_t from = g.ld32(src + 4);
    for (uint32_t half = 0; half < 0x40; half += 0x20)
    {
        uint64_t w[4];
        for (uint32_t i = 0; i < 4; ++i)
            w[i] = g.ldu64(from + 0x10 + half + i * 8);
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(dst + half + i * 8, w[i]);
        if (half == 0x20)
            setReg64(ctx, 3, w[0]);
    }
    ret(ctx, from);
}
