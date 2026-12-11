// 0x22AAC8 NewRegistryNode(): takes a node from the free list at the engine globals offset *0x6B3EA0 (+0xC;
// RwFreeListAlloc, hint 0x30016). Sets type 6, clears bytes 1..3 and +4, links it at the front of the list there
// (link at node+0x10), makes node+8 an empty list and announces it (0x24E560(0x5C0460, node, ...)). Returns the
// node, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22AAC8, NewRegistryNode22AAC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const auto head = [&] { return g.ld32(0x6B3EA0u) + rw_engine::kGlobals; };
    const uint32_t node = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc),
                               {g.ld32(head() + 0xCu), 0x30016u});
    if (node == 0)
        return ret(ctx, 0);
    g.st8(node + 1u, 0);
    g.st8(node, 6);
    g.st8(node + 2u, 0);
    g.st8(node + 3u, 0);
    g.st32(node + 4u, 0);
    const uint32_t link = node + 0x10u, children = node + 8u;
    g.st32(node + 0x10u, g.ld32(head()));
    g.st32(node + 0x14u, head());
    const uint32_t first = g.ld32(head());
    g.st32(first + 4u, link);
    g.st32(head(), link);
    g.st32(node + 0xCu, children);
    g.st32(node + 8u, children);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C0460u, node, first, link, children});
    return ret(ctx, node);
}
