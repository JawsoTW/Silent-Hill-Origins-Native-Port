// 0x14EE38 CopyMatrix140_14EE38(dst, src): copies src's matrix +0x140 (0x40 bytes) to dst. Reached through a pointer
// (addiu at 0x14E444; funcs2 starts it 2 words early at 0x14EE30, a dead tail). The game copies by doublewords in v0,
// v1, a2, a3 and leaves the last four there.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14EE38, CopyMatrix140_14EE38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    for (uint32_t half = 0; half < 0x40; half += 0x20)
    {
        const uint64_t a = g.ldu64(src + 0x140 + half), b = g.ldu64(src + 0x148 + half);
        const uint64_t c = g.ldu64(src + 0x150 + half), d = g.ldu64(src + 0x158 + half);
        g.stu64(dst + half, a);
        g.stu64(dst + half + 8, b);
        g.stu64(dst + half + 0x10, c);
        g.stu64(dst + half + 0x18, d);
        setReg64(ctx, 2, a);
        setReg64(ctx, 3, b);
        setReg64(ctx, 6, c);
        setReg64(ctx, 7, d);
    }
    retVoid(ctx);
}
