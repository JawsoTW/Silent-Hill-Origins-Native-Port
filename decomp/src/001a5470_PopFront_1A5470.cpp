// 0x1A5470 PopFront_1A5470(head): the first node of the list at *head (0 when empty), unlinked (*head = its +0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A5470, PopFront_1A5470, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 0);
    const uint32_t node = g.ld32(head);
    if (node != 0)
        g.st32(head, g.ld32(node));
    ret(ctx, node);
}
