// 0x24C758 FreeListPurge24C758(freeList) (RenderWare RwFreeListPurge): walks the list of blocks (ring at +0x10;
// next +0, prev +4). Each block is unlinked; when 0x24C608(block + 8, the list's word at +8) says it is unused the
// block is RwFreed and counted, else it goes back at the front of the ring. Returns the count times the word at +0.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24C758, FreeListPurge24C758, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: callees see the same stack addresses
    const uint32_t list = arg(ctx, 0), head = list + 0x10u;
    const uint32_t entries = g.ld32(list + 8u);
    int32_t freed = 0;
    uint32_t block = g.ld32(head);
    while (block != head)
    {
        const uint32_t prev = g.ld32(block + 4u);
        g.st32(prev, g.ld32(block));
        g.st32(g.ld32(block) + 4u, g.ld32(block + 4u));
        const uint32_t next = g.ld32(block);
        setReg(ctx, 6, prev);
        if (call(rdram, ctx, runtime, 0x24C608u, {block + 8u, entries}) != 0)
        {
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {block});
            ++freed;
        }
        else
        {
            g.st32(block + 4u, head);
            g.st32(block, g.ld32(head));
            g.st32(g.ld32(head) + 4u, block);
            g.st32(head, block);
        }
        block = next;
    }
    const int64_t product = static_cast<int64_t>(freed) * static_cast<int32_t>(g.ld32(list));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    return ret(ctx, static_cast<uint32_t>(product));
}
