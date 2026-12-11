// 0x168A50 TotalSize3386B4(): the word at 0x3386B4 plus +0x70 of every node of the list at 0x3386AC (next at +0x4C),
// at most 0x3FF (signed).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x168A50, TotalSize3386B4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t total = g.ld32(0x3386B4u);
    for (uint32_t n = g.ld32(0x3386ACu); n != 0;)
    {
        const uint32_t v = g.ld32(n + 0x70);
        n = g.ld32(n + 0x4C);
        total += v;
    }
    ret(ctx, static_cast<int32_t>(total) < 0x400 ? total : 0x3FFu);
}
