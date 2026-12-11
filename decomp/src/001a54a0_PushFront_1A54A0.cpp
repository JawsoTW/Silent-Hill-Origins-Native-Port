// 0x1A54A0 PushFront_1A54A0(head, node): node->next (+0) = *head, *head = node; returns the old head.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A54A0, PushFront_1A54A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 0), node = arg(ctx, 1);
    const uint32_t old = g.ld32(head);
    g.st32(node, old);
    g.st32(head, node);
    ret(ctx, old);
}
