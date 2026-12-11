// 0x21AFD8 ListRemoveC(list, item): list {+0 head, +4 count}, items linked by +0xC. Unlinks item (its +0xC = 0,
// count - 1) and returns 0; -1 if item is null or not in the list (compared as the whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21AFD8, ListRemoveC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), item = arg(ctx, 1);
    const uint64_t key = reg64(ctx, 5);
    if (key == 0)
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t head = g.ld32(list);
    if (head == 0)
        return ret(ctx, 0xFFFFFFFFu);
    if (sext(head) == key)
    {
        const uint32_t next = g.ld32(item + 0xCu);
        g.st32(list, next);
        g.st32(item + 0xCu, 0);
    }
    else
    {
        uint32_t prev = head;
        if (g.ld32(prev + 0xCu) == 0)
            return ret(ctx, 0xFFFFFFFFu);
        uint32_t cur = g.ld32(prev + 0xCu);
        for (;;)
        {
            if (sext(cur) == key)
                break;
            prev = cur;
            if (g.ld32(cur + 0xCu) == 0)
                return ret(ctx, 0xFFFFFFFFu);
            cur = g.ld32(prev + 0xCu);
        }
        g.st32(prev + 0xCu, g.ld32(cur + 0xCu));
        g.st32(cur + 0xCu, 0);
    }
    g.st32(list + 4u, g.ld32(list + 4u) - 1u);
    ret(ctx, 0);
}
