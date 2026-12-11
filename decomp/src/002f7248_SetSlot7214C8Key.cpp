// 0x2F7248 SetSlot7214C8Key(i, key): copies the 16 bytes at key (any alignment) to +8 of entry i of the 36-byte table
// at 0x7214C8. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F7248, SetSlot7214C8Key, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = 0x7214C8u + arg(ctx, 0) * 0x24u, key = arg(ctx, 1);
    uint8_t buf[16];
    for (uint32_t i = 0; i < 16; ++i) // both halves read before either is written, as the original
        buf[i] = g.ld8(key + i);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(e + 8 + i, buf[i]);
    ret(ctx, 1);
}
