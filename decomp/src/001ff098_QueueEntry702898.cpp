// 0x1FF098 QueueEntry702898(value, data8): adds an entry to the 16-byte-entry queue at 0x702898 (count at 0x5C0128): {
// 1, 8 bytes of data8, value }; returns the entry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF098, QueueEntry702898, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(0x5C0128u);
    const uint32_t e = 0x702898u + n * 16;
    g.st32(e, 1);
    for (uint32_t i = 0; i < 8; ++i) // any alignment
        g.st8(e + 4 + i, g.ld8(arg(ctx, 1) + i));
    g.st32(e + 0xC, arg(ctx, 0));
    g.st32(0x5C0128u, n + 1);
    ret(ctx, e);
}
