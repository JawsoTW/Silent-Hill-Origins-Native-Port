// 0x2E1070 WriteSwapped(cursor, src, size): writes the 1-, 2- or 4-byte value at src big-endian (bytes swapped) at
// *cursor and moves *cursor on by size; any other size does nothing. (Used to write big-endian file data.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E1070, WriteSwapped, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cursor = arg(ctx, 0), src = arg(ctx, 1), size = arg(ctx, 2);
    if (size == 1)
    {
        const uint32_t out = g.ld32(cursor);
        g.st8(out, g.ld8(src));
        g.st32(cursor, out + 1);
        return ret(ctx, out + 1);
    }
    if (size == 2)
    {
        const uint32_t h = g.ld16(src);
        const uint32_t out = g.ld32(cursor);
        g.st16(out, static_cast<uint16_t>((h << 8) | (h >> 8)));
        g.st32(cursor, out + 2);
        return ret(ctx, h >> 8);
    }
    if (size == 4)
    {
        const uint32_t w = g.ld32(src);
        const uint32_t out = g.ld32(cursor);
        const uint32_t swapped = (w << 24) | ((w & 0xFF00u) << 8) | ((w >> 8) & 0xFF00u) | (w >> 24);
        g.st32(out, swapped);
        g.st32(cursor, out + 4);
        return ret(ctx, swapped);
    }
    ret(ctx, size < 3 ? 1u : 4u); // what the compare left in v0
}
