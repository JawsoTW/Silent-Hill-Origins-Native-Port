// 0x2B7EA0 CollectRingIds (list, start, out, seen, sort (t0)): walks the ring of 8-byte nodes at list +8 from node start (+2 next, +4 id) and
// writes each id whose bit is clear in the seen mask to out (halfwords); with sort they are then bubble sorted ascending.
// Returns how many
#include "decomp_d.h"

PS2X_DECOMP(0x2B7EA0, CollectRingIds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), start = arg(ctx, 1) & 0xFFFF, out = arg(ctx, 2), seen = arg(ctx, 3);
    const bool sort = reg64(ctx, 8) != 0;
    const uint32_t nodes = g.ld32(list + 8); // ids are read from the table as it was at the start
    uint32_t count = 0;
    for (uint32_t v = g.ld16(nodes + start * 8 + 2); v != start; v = g.ld16(g.ld32(list + 8) + v * 8 + 2))
    {
        const uint32_t id = g.ld16(nodes + v * 8 + 4);
        if ((g.ld32(seen + (id >> 5) * 4) & (1u << (id & 31))) == 0)
        {
            g.st16(out + count * 2, static_cast<uint16_t>(id));
            ++count;
        }
    }
    if (sort)
        for (uint32_t n = count; n >= 2; --n) // bubble sort
            for (uint32_t j = 0; j + 1 < n; ++j)
            {
                const uint16_t next = g.ld16(out + j * 2 + 2);
                if (next < g.ld16(out + j * 2))
                {
                    const uint16_t here = g.ld16(out + j * 2);
                    g.st16(out + j * 2, next);
                    g.st16(out + j * 2 + 2, here);
                }
            }
    ret(ctx, count);
}
