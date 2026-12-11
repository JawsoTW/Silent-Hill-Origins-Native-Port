// 0x24C310 RwFreeListCreate(entrySize, entriesPerBlock, alignment, hint) (RenderWare): a free list with one block
// allocated up front and no in-place space: 0x24C150 _rwFreeListCreateAndPreallocateSpace(entrySize,
// entriesPerBlock, alignment, 1, NULL, hint). Returns the free list.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24C310, RwFreeListCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t hint = reg64(ctx, 7);
    setReg64(ctx, 7, 1);    // numBlocksToPreallocate
    setReg64(ctx, 8, 0);    // inPlaceSpace
    setReg64(ctx, 9, hint); // a0-a2 (entrySize, entriesPerBlock, alignment) stay as they are
    call(rdram, ctx, runtime, 0x24C150u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
