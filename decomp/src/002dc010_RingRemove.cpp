// 0x2DC010 RingRemove(list, obj): list = {count +0, head link +4}; obj's link is at +0x20 {next +0x20, prev +0x24}.
// Walks the ring from the head until it finds obj or is back at the head, then (either way, as the original) takes
// obj out: count - 1, prev->next = next, next->prev = prev. Returns list.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DC010, RingRemove, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), obj = arg(ctx, 1);
    for (uint32_t link = g.ld32(list + 4); link != list + 4 && link - 0x20 != obj;)
        link = g.ld32(link);
    g.st32(list, g.ld32(list) - 1);
    g.st32(g.ld32(obj + 0x24), g.ld32(obj + 0x20));
    const uint32_t prev = g.ld32(obj + 0x24);
    g.st32(g.ld32(obj + 0x20) + 4, prev);
    ret(ctx, list);
}
