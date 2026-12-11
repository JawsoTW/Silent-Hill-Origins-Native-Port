// 0x24C358 DestroyListOwner(owner): unlinks and RwFrees every node of owner's list (head at +0x10). Unless flag
// bit 0 of owner+0x18 is set (then it returns 1 and keeps owner), owner itself is freed too: back into the free
// list at gp-0x7AC0 (RwFreeListFree) when there is one and it isn't owner itself, else with RwFree.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24C358, DestroyListOwner24C358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t owner = arg(ctx, 0);
    const uint32_t head = owner + 0x10u;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head)) {
        g.st32(g.ld32(node + 4u), g.ld32(node));
        const uint32_t next = g.ld32(node);
        g.st32(next + 4u, g.ld32(node + 4u));
        setReg(ctx, 5, next); // the game's a1 / a2 at the free call
        setReg(ctx, 6, node);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {node});
    }
    setReg(ctx, 6, head); // a2 = the head word the loop test read last
    if (g.ld32(owner + 0x18u) & 1u)
        return ret(ctx, 1);
    const uint32_t freeList = g.ld32(reg(ctx, 28) - 0x7AC0u);
    if (freeList != owner && freeList != 0)
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {freeList, owner});
    else
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {owner});
    ctx->pc = reg(ctx, 31); // returns what the free call returned
}
