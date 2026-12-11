// 0x2F21E0 InitChannels71B748(): resets both 0x898-byte records of the table at 0x71B748: +0x800 and +0x804 = -1,
// +0x888 = 1, +0x88C..+0x894 = 0, and the 2 bytes at +0x808 = the 2 bytes at 0x6B0158. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F21E0, InitChannels71B748, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t p = 0x71B748u + 0x808 + i * 0x898u;
        g.st32(p - 8, 0xFFFFFFFFu);
        g.st32(p - 4, 0xFFFFFFFFu);
        g.st32(p + 0x8C, 0);
        g.st32(p + 0x80, 1);
        g.st32(p + 0x84, 0);
        g.st32(p + 0x88, 0);
        const uint8_t c0 = g.ld8(0x6B0158u), c1 = g.ld8(0x6B0159u);
        g.st8(p, c0);
        g.st8(p + 1, c1);
    }
    ret(ctx, 1);
}
