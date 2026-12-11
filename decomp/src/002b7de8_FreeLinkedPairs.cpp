// 0x2B7DE8 FreeLinkedPairs (pool, i): while node i's next (8-byte nodes {u16 prev, next, ?, twin} at pool->+8) isn't i itself, the
// node after it and that node's twin are unlinked from their rings and pushed on the pool's free list (16-bit head at
// pool+0xC; the twin ends up on top, pointing at the first). v0 = i * 8 after the loop, &node i when it was empty
#include "decomp_d.h"

PS2X_DECOMP(0x2B7DE8, FreeLinkedPairs, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), i = arg(ctx, 1) & 0xFFFFu;
    const uint32_t nodes = g.ld32(pool + 8);
    auto node = [&](uint32_t n) { return nodes + (n << 3); };
    const uint32_t self = node(i);
    if (g.ld16(self + 2) == i)
    {
        ret(ctx, self);
        return;
    }
    do
    {
        const uint32_t n = g.ld16(node(i) + 2), a = node(n);
        // unlink n from its ring
        const uint32_t aNext = g.ld16(a + 2), aPrev = g.ld16(a), twin = g.ld16(a + 6);
        g.st16(node(aNext), static_cast<uint16_t>(aPrev));
        g.st16(node(aPrev) + 2, static_cast<uint16_t>(aNext));
        // and its twin from the other one
        const uint32_t b = node(twin);
        const uint32_t bNext = g.ld16(b + 2), bPrev = g.ld16(b);
        g.st16(node(bNext), static_cast<uint16_t>(bPrev));
        g.st16(node(bPrev) + 2, static_cast<uint16_t>(bNext));
        // both onto the free list
        g.st16(a + 2, g.ld16(pool + 0xC));
        g.st16(pool + 0xC, static_cast<uint16_t>(n));
        g.st16(b + 2, static_cast<uint16_t>(n));
        g.st16(pool + 0xC, static_cast<uint16_t>(twin));
    } while (g.ld16(self + 2) != i);
    ret(ctx, i << 3);
}
