// 0x15A578 AddPair_15A578(obj, a, b): records the pair of 0x38-byte entries a and b (obj->+0x35C, lower index first)
// in the pair list obj->+0x364 (8 bytes each: entry pointers; count +0x298). The list is made on first use (Alloc
// 0x202490 with (obj->+0x284 * 16, 2); +0x294 = +0x284 * 2, count 0). Pairs where both entries have +0x30 set are
// skipped (returns that +0x30). The new pair is written at the end, then the list is searched for its first copy; only
// a pair not yet listed raises the count. Returns the count (a == b: returns at once, v0 left as it was).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15A578, AddPair_15A578, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    int64_t first = static_cast<int64_t>(reg64(ctx, 5)), second = static_cast<int64_t>(reg64(ctx, 6));
    const Frame frame(ctx, 0x40);
    if (first == second)
        return retVoid(ctx);
    if (g.ld32(obj + 0x364) == 0)
    {
        const uint32_t n = g.ld32(obj + 0x284);
        g.st32(obj + 0x298, 0);
        g.st32(obj + 0x294, n * 2);
        g.st32(obj + 0x364, call(rdram, ctx, runtime, 0x202490u, {n << 4, 2}));
    }
    if (second < first)
        std::swap(first, second);
    const uint32_t entries = g.ld32(obj + 0x35C);
    const uint32_t low = static_cast<uint32_t>(first) * 0x38u + entries;
    const uint32_t high = static_cast<uint32_t>(second) * 0x38u + entries;
    setReg(ctx, 2, 0x38);
    setReg(ctx, 3, entries);
    setReg(ctx, 4, static_cast<uint32_t>(first) * 0x38u);
    setReg(ctx, 5, low);
    setReg(ctx, 6, high);
    if (g.ld32(low + 0x30) != 0)
    {
        if (const uint32_t other = g.ld32(high + 0x30); other != 0)
            return ret(ctx, other);
    }
    // append the pair at index count (the game reads count and list again for each store)
    {
        const uint32_t count = g.ld32(obj + 0x298);
        g.st32(count * 8 + g.ld32(obj + 0x364), low);
    }
    {
        const uint32_t count = g.ld32(obj + 0x298);
        g.st32(count * 8 + g.ld32(obj + 0x364) + 4, high);
    }
    // index of its first copy
    uint32_t index = 0;
    for (;;)
    {
        const uint32_t pair = index * 8 + g.ld32(obj + 0x364);
        if (g.ld32(pair) == low && g.ld32(pair + 4) == high)
            break;
        ++index;
    }
    setReg(ctx, 7, index);
    const uint32_t count = g.ld32(obj + 0x298);
    if (index != count)
        return ret(ctx, count);
    g.st32(obj + 0x298, index + 1);
    ret(ctx, index + 1);
}
