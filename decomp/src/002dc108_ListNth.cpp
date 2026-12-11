// 0x2DC108 ListNth(list, n): list = {count +0, then the head link at +4 (next at +0)}; returns the object (link - 0x20)
// of the n-th link after the first, or 0 if n > count, the list is empty or the walk gets back to the head.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DC108, ListNth, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const int32_t n = static_cast<int32_t>(arg(ctx, 1));
    const int32_t count = static_cast<int32_t>(g.ld32(list));
    if (count < n || count == 0)
        return ret(ctx, 0);
    uint32_t link = g.ld32(list + 4);
    for (int32_t i = 0; i < n; ++i)
        if ((link = g.ld32(link)) == list + 4)
            return ret(ctx, 0);
    ret(ctx, link - 0x20);
}
