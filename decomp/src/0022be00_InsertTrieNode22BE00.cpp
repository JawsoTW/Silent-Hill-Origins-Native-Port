// 0x22BE00 InsertTrieNode(owner, node, key, depth): walks depth levels of a 16-way tree, one key nibble per level
// (low nibble first; children at node+0x1C). A missing child is taken from owner's free list (+0x4004;
// RwFreeListAlloc, hint 0x30411) and its children cleared (0x22BD50); a new last-level node also gets
// 0x22B6B8. Returns the node reached.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22BE00, InsertTrieNode22BE00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: callees see the same stack addresses
    const uint32_t owner = arg(ctx, 0);
    uint32_t node = arg(ctx, 1);
    uint64_t key = reg64(ctx, 6), depth = reg64(ctx, 7);
    while (depth != 0) {
        const uint32_t nibble = static_cast<uint32_t>(key) & 0xFu;
        const uint32_t children = node + 0x1Cu;
        const uint32_t slot = children + (nibble << 2);
        if (g.ld32(slot) == 0) {
            const uint32_t child = call(rdram, ctx, runtime,
                                        g.ld32(rw_engine::kFreeListAlloc),
                                        {g.ld32(owner + 0x4004u), 0x30411u});
            g.st32(slot, child);
            call(rdram, ctx, runtime, 0x22BD50u, {child + 0x1Cu});
            if (depth == 1)
                call(rdram, ctx, runtime, 0x22B6B8u, {child});
        }
        key >>= 4;
        depth = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(depth) - 1u)));
        node = g.ld32(children + (nibble << 2));
    }
    return ret(ctx, node);
}
