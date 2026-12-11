// 0x177CA0 FreeBlocks_177CA0(obj): for each node {block, next} of the chain obj+0xA8 calls DecCountChain20
// (0x2049A0)(block) and, for a block (the chain is the list obj+0xA4: node {block, next, prev}), func_203758 (0x203758)(block), deletes block+4, stamps the block's list
// (block+0xC) with the vtable 0x696A48, unlinks and deletes every node of that list (head +4, tail +8, count +0;
// node next +4, prev +8) and deletes the block; then empties the list obj+0xA4 the same way. v0 = 0.
#include "ps2x_decomp.h"

namespace
{
    // unlinks and deletes every node of a {count, head, tail} list (node next +4, prev +8), as the game inlines it
    void deleteAllNodes(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime,
                        uint32_t list)
    {
        using namespace ps2x_decomp;
        uint32_t node;
        while ((node = g.ld32(list + 4)) != 0)
        {
            const uint32_t prev = g.ld32(node + 8), next = g.ld32(node + 4);
            if (prev == 0)
                g.st32(list + 4, next);
            else
                g.st32(prev + 4, next);
            const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
            if (after == 0)
                g.st32(list + 8, before);
            else
                g.st32(after + 8, before);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(list, g.ld32(list) - 1);
        }
    }
}

PS2X_DECOMP(0x177CA0, FreeBlocks_177CA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    constexpr uint32_t kListVtable = 0x696A48u;
    for (uint32_t node = g.ld32(obj + 0xA8); node != 0;)
    {
        const uint32_t block = g.ld32(node), next = g.ld32(node + 4);
        call(rdram, ctx, runtime, 0x2049A0u, {block});
        node = next;
        if (block == 0)
            continue;
        const uint32_t list = block + 0xC;
        call(rdram, ctx, runtime, 0x203758u, {block});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(block + 4)});
        const uint32_t head = g.ld32(list + 4);
        g.st32(list + 0xC, kListVtable);
        if (head != 0)
            deleteAllNodes(g, rdram, ctx, runtime, list);
        call(rdram, ctx, runtime, 0x2022E0u, {block});
    }
    deleteAllNodes(g, rdram, ctx, runtime, obj + 0xA4);
    ret(ctx, 0u);
}
