// 0x1FFB50 MapFind(out, map, key): std::map<unsigned, ...>::find: the tree's header is *map (root at header->+4);
// nodes: left +8, right +0xC, key +0x10. *out = the node with key *key, or the header (end()). Returns out.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FFB50, MapFind, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), map = arg(ctx, 1), keyp = arg(ctx, 2);
    uint32_t best = g.ld32(map); // lower bound so far: the header
    uint32_t n = g.ld32(best + 4);
    if (n != 0)
    {
        const uint32_t key = g.ld32(keyp);
        while (n != 0)
            if (g.ld32(n + 0x10) < key)
                n = g.ld32(n + 0xC);
            else
            {
                best = n;
                n = g.ld32(n + 8);
            }
    }
    const uint32_t end = g.ld32(map);
    g.st32(out, best != end && !(g.ld32(keyp) < g.ld32(best + 0x10)) ? best : end);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
