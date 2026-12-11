// 0x304FA0 SwapRemove24(array, item): array = {count +0, ..., entries +0xC} of 0x24-byte entries: the last entry is
// copied over item (unless item is the last; 32 bytes read then written, then the last word) and the count goes
// down by one. Returns the new count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x304FA0, SwapRemove24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t end = g.ld32(array) * 0x24u + g.ld32(array + 0xC);
    if (item != end - 0x24)
    {
        uint8_t buf[32];
        for (uint32_t i = 0; i < 32; ++i)
            buf[i] = g.ld8(end - 0x24 + i);
        for (uint32_t i = 0; i < 32; ++i)
            g.st8(item + i, buf[i]);
        g.st32(item + 0x20, g.ld32(end - 4));
    }
    const uint32_t count = g.ld32(array) - 1;
    g.st32(array, count);
    ret(ctx, count);
}
