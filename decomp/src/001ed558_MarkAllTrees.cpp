// 0x1ED558 MarkAllTrees(set): for each of the count (set+4) pairs at (word at set+8), 8 bytes each:
// 0x1EBF70(pair.second) (TreeMarkAll50). Returns 0 (the count when it is <= 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ED558, MarkAllTrees, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    const uint32_t n0 = g.ld32(set + 4u);
    uint32_t p = g.ld32(set + 8u);
    if (static_cast<int32_t>(n0) <= 0)
        return ret(ctx, n0);
    int32_t k = 0;
    bool more;
    do
    {
        const uint32_t t = g.ld32(p + 4u);
        ++k;
        p += 8u;
        call(rdram, ctx, runtime, 0x1EBF70u, {t});
        more = k < static_cast<int32_t>(g.ld32(set + 4u));
    } while (more);
    ret(ctx, 0);
}
