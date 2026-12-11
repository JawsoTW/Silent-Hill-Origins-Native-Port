// 0x1804A8 AddToList3389E8(item): the list at the word 0x3389E8 (nodes {item, next}) is searched for a node whose
// item has the same key (+0x34) as item; that node (or a new 8-byte one from func_2023C0 (0x2023C0)(8, 2)) gets
// item and is put in front: node->next = the old head, head = node. Returns the old head.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1804A8, AddToList3389E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kHead = 0x3389E8u;
    const uint32_t item = arg(ctx, 0);
    const uint32_t key = g.ld32(item + 0x34);
    uint32_t node = g.ld32(kHead);
    for (; node != 0; node = g.ld32(node + 4))
    {
        const uint32_t other = g.ld32(node);
        if (other != 0 && g.ld32(other + 0x34) == key)
            break;
    }
    if (node == 0)
    {
        call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
        node = reg(ctx, 2);
    }
    g.st32(node, item);
    const uint32_t oldHead = g.ld32(kHead);
    g.st32(node + 4, oldHead);
    g.st32(kHead, node);
    ret(ctx, oldHead);
}
