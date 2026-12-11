// 0x258930 FreeList12Destroy(obj): frees obj's buffer at +8 with RwFree (clearing the word) when set, then gives obj
// back to the free list at gp-0x7A10 (made by 0x258688 OpenFreeList12) with RwFreeListFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x258930, FreeList12Destroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t buffer = g.ld32(obj + 8u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
    {
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, rw_engine::kGlobals);
        setReg(ctx, 3, rwFree);
        call(rdram, ctx, runtime, rwFree);
        g.st32(obj + 8u, 0);
    }
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(reg(ctx, 28) - 0x7A10u), obj});
    ret(ctx, 1);
}
