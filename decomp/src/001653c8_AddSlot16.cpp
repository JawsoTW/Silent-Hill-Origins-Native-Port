// 0x1653C8 AddSlot16(obj): the index of the first free 16-byte slot (all four words 0) among obj's slots (from +8,
// count: byte at +0x1008), or else the count, which then goes up by one (a new slot at the end). Returns the index.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1653C8, AddSlot16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld8(obj + 0x1008);
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t e = obj + 8 + i * 16;
        if (g.ld32(e) == 0 && g.ld32(e + 4) == 0 && g.ld32(e + 8) == 0 && g.ld32(e + 0xC) == 0)
            return ret(ctx, i);
    }
    g.st8(obj + 0x1008, static_cast<uint8_t>(n + 1));
    ret(ctx, n);
}
