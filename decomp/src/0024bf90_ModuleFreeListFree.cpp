// 0x24BF90 ModuleFreeListFree(obj): gives obj back to the free list kept in a module's globals (the module's offset
// into RwEngineInstance is at 0x6B3F60; the free list is the first word there) with RwFreeListFree (memoryFuncs).
// Always returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24BF90, ModuleFreeListFree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t moduleGlobals = g.ld32(0x6B3F60u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 6, moduleGlobals);
    setReg64(ctx, 5, obj);
    setReg(ctx, 4, g.ld32(moduleGlobals));
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree);
    ret(ctx, 1);
}
