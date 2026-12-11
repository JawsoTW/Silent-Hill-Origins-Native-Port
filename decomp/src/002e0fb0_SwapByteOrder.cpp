// 0x2E0FB0 SwapByteOrder (buf, bytes, width): swaps the byte order of every 2-byte (width 2) or 4-byte (width 4) value in the
// buffer; any other width does nothing. v0 = 4 when nothing was done, else the last value's original high byte
// (width 2) or the last swapped word (width 4)
#include "decomp_d.h"

PS2X_DECOMP(0x2E0FB0, SwapByteOrder, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    const uint32_t bytes = arg(ctx, 1);
    const uint64_t width = reg64(ctx, 6);
    uint32_t v0 = 4;
    if (width == 2)
    {
        for (uint32_t n = bytes >> 1, i = 0; i < n; ++i, p += 2)
        {
            const uint32_t h = g.ld16(p);
            v0 = h >> 8;
            g.st16(p, static_cast<uint16_t>(((h & 0xFFu) << 8) | v0));
        }
    }
    else if (width == 4)
    {
        for (uint32_t n = bytes >> 2, i = 0; i < n; ++i, p += 4)
        {
            const uint32_t w = g.ld32(p);
            v0 = (w << 24) | ((w & 0xFF00u) << 8) | ((w & 0xFF0000u) >> 8) | (w >> 24);
            g.st32(p, v0);
        }
    }
    ret(ctx, v0);
}
