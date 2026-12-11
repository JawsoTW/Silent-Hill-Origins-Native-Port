// 0x2DC0D0 FindInRingByKey18(list, key): walks the ring of links from list->+4 (next at +0; each link is +0x20 into
// its object) and returns the first object whose +0x18 is key, or 0 when the walk is back at list+4. Quirk: the first
// link is checked before the ring end test, so an empty ring checks the head's own "object" too.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DC0D0, FindInRingByKey18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 0) + 4, key = arg(ctx, 1);
    uint32_t link = g.ld32(head);
    for (;;)
    {
        const uint32_t obj = link - 0x20;
        if (g.ld32(obj + 0x18) == key)
            return ret(ctx, obj);
        link = g.ld32(link);
        if (link == head)
            return ret(ctx, 0);
    }
}
