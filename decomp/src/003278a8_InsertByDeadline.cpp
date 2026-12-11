// 0x3278A8 InsertByDeadline(node): inserts node into the list headed at 0x6885A8 (next +0, prev +4), sorted by
// +0x20 + +0x10 - +0x18 (64-bit, unsigned): before the first node with a later value. v0 is left 0x688590.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3278A8, InsertByDeadline, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    auto key = [&](uint32_t n) { return g.ld64(n + 0x20) + g.ld64(n + 0x10) - g.ld64(n + 0x18); };
    const uint64_t k = key(node);
    uint32_t prev = 0, at = g.ld32(0x6885A8u);
    while (at != 0 && !(k < key(at)))
    {
        prev = at;
        at = g.ld32(at);
    }
    g.st32(node + 4, prev);
    g.st32(node, at);
    if (at != 0)
        g.st32(at + 4, node);
    g.st32(prev != 0 ? prev : 0x6885A8u, node);
    ret(ctx, 0x688590u);
}
