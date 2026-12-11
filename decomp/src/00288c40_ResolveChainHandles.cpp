// 0x288C40 ResolveChainHandles(node): for each node of the chain (next at +0x14) whose handle (+4) is still -1:
// handle = 0x24A530(node->id), node->id = 0x24A538(node->id); stops at the first node already resolved (or the end).
// Returns node. The game calls itself for the next node; so does this, each level with its own stack frame.
#include "ps2x_decomp.h"

namespace
{
uint32_t resolveChain(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t node)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    if (node == 0)
        return 0;
    if (g.ld32(node + 4u) != 0xFFFFFFFFu)
        return node;
    const uint32_t handle = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(node)});
    const uint32_t id = call(rdram, ctx, runtime, 0x24A538u, {g.ld32(node)});
    g.st32(node + 4u, handle);
    const uint32_t next = g.ld32(node + 0x14u);
    g.st32(node, id);
    setReg(ctx, 4, next);
    resolveChain(rdram, ctx, runtime, next);
    return node;
}
}

PS2X_DECOMP(0x288C40, ResolveChainHandles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    ret(ctx, resolveChain(rdram, ctx, runtime, arg(ctx, 0)));
}
