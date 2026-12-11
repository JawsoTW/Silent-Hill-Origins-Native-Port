// 0x1BE978 InitOrder4(obj, up): obj->+0xE0 = up, +0xDC = 1, +0xE4 = 0, then numbers the four 0x2C-byte records:
// up: +0x54/+0x80/+0xAC/+0xD8 = 0..3 and +0x28 = -1; else +0xAC/+0x80/+0x54/+0x28 = 4..1 and +0xD8 = -1.
// Returns -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE978, InitOrder4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), up = arg(ctx, 1);
    g.st32(obj + 0xE0, up);
    g.st32(obj + 0xDC, 1);
    g.st32(obj + 0xE4, 0);
    if (up != 0)
    {
        for (uint32_t i = 0; i < 4; ++i)
            g.st32(obj + 0x54 + i * 0x2C, i);
        g.st32(obj + 0x28, 0xFFFFFFFFu);
    }
    else
    {
        for (uint32_t i = 0; i < 4; ++i)
            g.st32(obj + 0xAC - i * 0x2C, 4 - i);
        g.st32(obj + 0xD8, 0xFFFFFFFFu);
    }
    ret(ctx, 0xFFFFFFFFu);
}
