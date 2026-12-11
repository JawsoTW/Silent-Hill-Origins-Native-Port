// 0x22D348 DestroyPool4000(owner): 0x22D2A8(owner, owner->word_4000, the word at gp-0x7C08), clears word_4000, then
// destroys the free list at owner+0x4004 (0x24C418 RwFreeListDestroy). Returns what that returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22D348, DestroyPool4000, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t owner = arg(ctx, 0);
    setReg(ctx, 6, g.ld32(reg(ctx, 28) - 0x7C08u));
    setReg(ctx, 5, g.ld32(owner + 0x4000u));
    call(rdram, ctx, runtime, 0x22D2A8u);
    const uint32_t freeList = g.ld32(owner + 0x4004u);
    g.st32(owner + 0x4000u, 0);
    call(rdram, ctx, runtime, 0x24C418u, {freeList});
    ctx->pc = reg(ctx, 31);
}
