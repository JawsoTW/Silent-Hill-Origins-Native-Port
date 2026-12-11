// 0x1A5408 InitPool_1A5408(pool, size, count, buf): pool {+0 head = buf, +4 buf, +8 size, +0xC count, +0x10 end =
// buf + size * count}; links the items into a free list as 0x1A53B8 does (while size < bytes left, unsigned; size
// compared as the whole register the first time). Returns the end.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A5408, InitPool_1A5408, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), buf = arg(ctx, 3);
    uint32_t left = arg(ctx, 1) * arg(ctx, 2);
    g.st32(pool + 8u, arg(ctx, 1));
    g.st32(pool + 0xCu, arg(ctx, 2));
    g.st32(pool + 4u, buf);
    g.st32(pool, buf);
    uint32_t p = buf;
    if (reg64(ctx, 5) < sext(left))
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
        } while (more);
    }
    g.st32(p, 0);
    const uint32_t cnt = g.ld32(pool + 0xCu);
    const uint32_t size = g.ld32(pool + 8u);
    const uint32_t end = g.ld32(pool + 4u) + cnt * size;
    g.st32(pool + 0x10u, end);
    ret(ctx, end);
}
