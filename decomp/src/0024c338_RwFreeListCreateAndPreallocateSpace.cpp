// 0x24C338 RwFreeListCreateAndPreallocateSpace(entrySize, entriesPerBlock, alignment, numBlocks, inPlaceSpace, hint)
// (RenderWare): the public name of 0x24C150 _rwFreeListCreateAndPreallocateSpace; same arguments, same result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24C338, RwFreeListCreateAndPreallocateSpace, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x24C150u); // all six arguments passed through
    ctx->pc = reg(ctx, 31);
}
