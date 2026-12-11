// 0x22CAB8 TrieNodeLookup(node, key, depth): walks down a 16-way tree one nibble of key at a time (lowest nibble
// first; children at +0x1C, 16 words) for depth levels and returns the byte at +0x18 of the node it ends on.
// The game does this by calling itself once per level; this is the same walk as a loop.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22CAB8, TrieNodeLookup, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t node = arg(ctx, 0);
    uint64_t key = reg64(ctx, 5);
    uint64_t depth = reg64(ctx, 6); // the first test is on the whole register, then it counts down in 32 bits
    while (depth != 0)
    {
        node = g.ld32(node + 0x1Cu + static_cast<uint32_t>(key & 0xF) * 4u);
        key >>= 4;
        depth = sext(static_cast<uint32_t>(depth) - 1u);
    }
    ret(ctx, g.ld8(node + 0x18u));
}
