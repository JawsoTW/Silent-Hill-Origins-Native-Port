// 0x238160 FillAndScatter(table, size, pairs, pairCount): fills the size words of table with 0x238158 (a default
// handler address), then for each {index, value} word pair stores value at table[index] when 0 <= index < size.
// Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238160, FillAndScatter, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    const int64_t size = static_cast<int64_t>(reg64(ctx, 5));
    uint32_t pairs = arg(ctx, 2);
    if (size > 0)
    {
        uint32_t p = table, left = static_cast<uint32_t>(size);
        do
        {
            g.st32(p, 0x238158u);
            p += 4;
        } while (--left != 0);
    }
    uint64_t left = reg64(ctx, 7);
    while (left != 0)
    {
        left = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(left) - 1)));
        const int32_t index = static_cast<int32_t>(g.ld32(pairs));
        if (index < size && index >= 0)
            g.st32((static_cast<uint32_t>(index) << 2) + table, g.ld32(pairs + 4));
        pairs += 8;
    }
    ret(ctx, 0);
}
