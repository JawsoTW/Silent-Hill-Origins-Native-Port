// 0x289698 FreeToList7068DC(obj): gives obj back to the free list at 0x7068DC with RwFreeListFree (memoryFuncs).
// Returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x289698, FreeToList7068DC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, g.ld32(0x7068DCu));
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 6, 0x700000u);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree);
    ctx->pc = reg(ctx, 31);
}
