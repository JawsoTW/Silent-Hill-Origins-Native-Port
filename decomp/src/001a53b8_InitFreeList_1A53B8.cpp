// 0x1A53B8 InitFreeList_1A53B8(pool): pool {+0 head, +4 buffer, +8 item size, +0xC count}: head = buffer and each
// item's first word points at the next, the last one 0. Total = size * count; items are linked while size < the
// bytes left (unsigned). v0 is left as the last item (0 if none was linked).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A53B8, InitFreeList_1A53B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0);
    const uint32_t size = g.ld32(pool + 8u);
    const uint32_t count = g.ld32(pool + 0xCu);
    const uint32_t buf = g.ld32(pool + 4u);
    uint32_t left = size * count;
    uint32_t p = buf;
    g.st32(pool, buf);
    uint32_t v0 = size < left ? 1u : 0u;
    if (v0)
    {
        bool more;
        do
        {
            const uint32_t next = p + g.ld32(pool + 8u);
            g.st32(p, next);
            const uint32_t sz = g.ld32(pool + 8u);
            left -= sz;
            more = sz < left;
            p = next;
            v0 = next;
        } while (more);
    }
    g.st32(p, 0);
    ret(ctx, v0);
}
