// 0x1513F8 ReleaseNode2894(obj, key): finds the node with +0 = key (whole register compared) in the in-use list at
// obj+0x2894 (nodes {key, next +4, prev +8}), unlinks it (count +0x2898 - 1) and pushes it on the free list at
// obj+0x288C (count +0x2890 + 1, returned); +0x28A0 + 1 too. Not found: returns the last key looked at (v0 left as it
// was for an empty list).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1513F8, ReleaseNode2894, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t n = g.ld32(obj + 0x2894);
    if (n == 0)
        return retVoid(ctx);
    for (;;)
    {
        const uint32_t key = g.ld32(n);
        if (sext(key) == reg64(ctx, 5))
            break;
        n = g.ld32(n + 4);
        if (n == 0)
            return ret(ctx, key);
    }
    const uint32_t prev = g.ld32(n + 8);
    if (prev != 0)
        g.st32(prev + 4, g.ld32(n + 4));
    const uint32_t next = g.ld32(n + 4);
    if (next != 0)
        g.st32(next + 8, g.ld32(n + 8));
    if (g.ld32(obj + 0x2894) == n)
        g.st32(obj + 0x2894, g.ld32(n + 4));
    g.st32(obj + 0x2898, g.ld32(obj + 0x2898) - 1);
    const uint32_t head = g.ld32(obj + 0x288C);
    if (head != 0)
        g.st32(head + 8, n);
    const uint32_t head2 = g.ld32(obj + 0x288C);
    g.st32(n + 8, 0);
    g.st32(n + 4, head2);
    g.st32(obj + 0x288C, n);
    const uint32_t freeCount = g.ld32(obj + 0x2890) + 1, total = g.ld32(obj + 0x28A0) + 1;
    g.st32(obj + 0x2890, freeCount);
    g.st32(obj + 0x28A0, total);
    ret(ctx, freeCount);
}
