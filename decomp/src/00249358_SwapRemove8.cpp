// 0x249358 SwapRemove8(array, item): array = {..., entries +0xC, count +0x14} of 8-byte entries {?, owner +4}: the
// last entry is copied over item (unless item is the last), the moved entry's owner->+0xC is pointed at item, and
// the count goes down by one. Returns the new count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249358, SwapRemove8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t last = g.ld32(array + 0xC) + (g.ld32(array + 0x14) << 3) - 8;
    if (last != item)
    {
        uint8_t buf[8];
        for (uint32_t i = 0; i < 8; ++i)
            buf[i] = g.ld8(last + i);
        for (uint32_t i = 0; i < 8; ++i)
            g.st8(item + i, buf[i]);
        g.st32(g.ld32(item + 4) + 0xC, item);
    }
    const uint32_t count = g.ld32(array + 0x14) - 1;
    g.st32(array + 0x14, count);
    ret(ctx, count);
}
