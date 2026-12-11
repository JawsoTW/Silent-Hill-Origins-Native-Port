// 0x22D2A8 FreeTreeNode22D2A8(owner, node, depth) (16-way tree): frees a node and, above depth 0, its 16 children
// (+0x1C..) first, each one level down; nodes go back to the owner's free list (+0x4004, RwFreeListFree). NULL
// does nothing.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22D2A8, FreeTreeNode22D2A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t owner = arg(ctx, 0), node = arg(ctx, 1);
    const int32_t depth = static_cast<int32_t>(arg(ctx, 2));
    if (node == 0)
        return retVoid(ctx);
    if (depth > 0)
    {
        for (uint32_t i = 0; i < 16; ++i)
            call(rdram, ctx, runtime, 0x22D2A8u, {owner, g.ld32(node + 0x1Cu + 4u * i), static_cast<uint32_t>(depth - 1)});
    }
    const uint32_t freed = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {g.ld32(owner + 0x4004u), node});
    return ret(ctx, freed);
}
