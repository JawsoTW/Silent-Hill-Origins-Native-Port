// 0x151360 TakeFreeNode2(obj, value): takes the first node of obj's free list (+0x288C head, +0x2890 count; links:
// next +4, prev +8), puts it at the front of the used list (+0x2894 head, +0x2898 count), counts +0x28A0 down and
// stores value at the node's +0. Returns the new used count. An empty free list: value goes to address 0 and v0 is
// left as it was.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x151360, TakeFreeNode2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t n = g.ld32(obj + 0x288C);
    if (n == 0)
    {
        g.st32(0, value);
        return retVoid(ctx);
    }
    const uint32_t prev = g.ld32(n + 8);
    if (prev != 0)
        g.st32(prev + 4, g.ld32(n + 4));
    const uint32_t next = g.ld32(n + 4);
    if (next != 0)
        g.st32(next + 8, g.ld32(n + 8));
    if (g.ld32(obj + 0x288C) == n)
        g.st32(obj + 0x288C, g.ld32(n + 4));
    g.st32(obj + 0x2890, g.ld32(obj + 0x2890) - 1);
    const uint32_t used = g.ld32(obj + 0x2894);
    if (used != 0)
        g.st32(used + 8, n);
    const uint32_t head = g.ld32(obj + 0x2894);
    g.st32(n + 8, 0);
    g.st32(n + 4, head);
    g.st32(obj + 0x2894, n);
    const uint32_t count = g.ld32(obj + 0x2898) + 1;
    g.st32(obj + 0x2898, count);
    g.st32(obj + 0x28A0, g.ld32(obj + 0x28A0) - 1);
    g.st32(n, value);
    ret(ctx, count);
}
