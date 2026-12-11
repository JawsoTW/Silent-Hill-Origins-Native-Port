// 0x2F2240 InitChannel71B748(i): resets record i (0x898 bytes) of the table at 0x71B748 (see 0x2F21E0
// InitChannels71B748): +0x800 and +0x804 = -1, +0x894 = 0, +0x888 = 1, +0x88C and +0x890 = 0, and the 2 bytes at
// +0x808 = the 2 bytes at 0x6B0158. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F2240, InitChannel71B748, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = 0x71B748u + arg(ctx, 0) * 0x898u;
    g.st32(r + 0x800, 0xFFFFFFFFu);
    g.st32(r + 0x804, 0xFFFFFFFFu);
    g.st32(r + 0x894, 0);
    g.st32(r + 0x888, 1);
    g.st32(r + 0x88C, 0);
    g.st32(r + 0x890, 0);
    const uint8_t c0 = g.ld8(0x6B0158u), c1 = g.ld8(0x6B0159u);
    g.st8(r + 0x808, c0);
    g.st8(r + 0x809, c1);
    ret(ctx, 1);
}
