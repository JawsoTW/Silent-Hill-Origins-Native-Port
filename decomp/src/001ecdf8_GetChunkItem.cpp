// 0x1ECDF8 GetChunkItem(list, index): items are kept 8 to a chunk (chunks chained from list->+0x20, next at +0; items
// of 64 bytes from chunk+0x10). Returns item index's address, or 0 if the chain is too short.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ECDF8, GetChunkItem, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t index = static_cast<int32_t>(arg(ctx, 1));
    uint32_t chunk = g.ld32(arg(ctx, 0) + 0x20);
    const int32_t q = index / 8, rem = index - q * 8;
    if (chunk == 0)
        return ret(ctx, 0);
    for (int32_t i = q; i > 0; --i)
        if ((chunk = g.ld32(chunk)) == 0)
            return ret(ctx, 0);
    ret(ctx, chunk + static_cast<uint32_t>(rem) * 64 + 0x10);
}
