// 0x2E1578 RingUnlink2E1578 (owner, link): finds the node whose +0xC is link in owner's chain (first owner->+8, next at +0, the
// end marker owner->+0xC) and unlinks it: prev->+0 = next unless prev is the end marker, next->+4 = prev unless
// next is. Returns prev (or the marker when next is the marker); not found: the marker + 0xC
#include "decomp_d.h"

PS2X_DECOMP(0x2E1578, RingUnlink2E1578, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), link = arg(ctx, 1);
    uint32_t n = g.ld32(owner + 8);
    while (n + 0xC != link)
    {
        n = g.ld32(n);
        if (n == g.ld32(owner + 0xC))
        {
            ret(ctx, n + 0xC);
            return;
        }
    }
    const uint32_t prev = g.ld32(n + 4);
    if (prev != g.ld32(owner + 0xC))
        g.st32(prev, g.ld32(n));
    const uint32_t end = g.ld32(owner + 0xC), next = g.ld32(n);
    if (next == end)
    {
        ret(ctx, end);
        return;
    }
    const uint32_t p = g.ld32(n + 4);
    g.st32(next + 4, p);
    ret(ctx, p);
}
