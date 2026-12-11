// 0x2E3F00 ContainsItem (list, item): 1-style lookup in the ring headed at list + 0x10 (links at +0x18 of each item): returns list
// when item is on it, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2E3F00, ContainsItem, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t head = list + 0x10;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        if (link - 0x18 == item)
        {
            ret(ctx, list);
            return;
        }
    }
    ret(ctx, 0);
}
