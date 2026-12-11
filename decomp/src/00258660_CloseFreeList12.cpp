// 0x258660 CloseFreeList12(): if the free list at gp-0x7A10 (made by 0x258688 OpenFreeList12) exists, destroys it
// (0x24C418 RwFreeListDestroy) and clears the word. v0 as the callee leaves it; unchanged when there was none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x258660, CloseFreeList12, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint32_t freeList = g.ld32(reg(ctx, 28) - 0x7A10u);
    if (freeList == 0)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x24C418u, {freeList});
    g.st32(reg(ctx, 28) - 0x7A10u, 0);
    ctx->pc = reg(ctx, 31);
}
