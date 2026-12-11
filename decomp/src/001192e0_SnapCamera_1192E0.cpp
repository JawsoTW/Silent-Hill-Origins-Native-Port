// 0x1192E0 SnapCamera_1192E0(camera): a method (reached through the table at 0x68ADAC; funcs2 starts it 4 words early
// at
// 0x1192D0, a dead delay slot). Sets +0x50. While +0x238, the camera jumps to its set matrix +0x110 (right, up, at,
// position +0x140): into *+0x40's matrix +0x10 and the last good matrix +0x190, with the camera +0xD4, eye +0xE0 and
// look point +0xEC at its position, and a reset (+0x20C). A fixed cut waiting (+0x280 without +0x288) takes the look
// point as its point +0x274 (+0x284). Returns what the game leaves in v0: +0x288 when +0x280, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1192E0, SnapCamera_1192E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    g.st32(self + 0x50, 1);
    if (g.ld32(self + 0x238) != 0)
    {
        const uint32_t matrix = g.ld32(self + 0x40) + 0x10;
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.stu64(matrix + o, g.ldu64(self + 0x110 + o));
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.stu64(self + 0x190 + o, g.ldu64(self + 0x110 + o));
        for (uint32_t at : {0xD4u, 0xE0u, 0xECu})
        {
            g.stu64(self + at, g.ldu64(self + 0x140));
            g.st32(self + at + 8, g.ld32(self + 0x148));
        }
        g.st32(self + 0x20C, 1);
    }
    uint32_t v0 = g.ld32(self + 0x280);
    if (v0 != 0)
    {
        v0 = g.ld32(self + 0x288);
        if (v0 == 0)
        {
            g.stu64(self + 0x274, g.ldu64(self + 0xEC));
            g.st32(self + 0x27C, g.ld32(self + 0xF4));
            g.st32(self + 0x284, 1);
        }
    }
    ret(ctx, v0);
}
