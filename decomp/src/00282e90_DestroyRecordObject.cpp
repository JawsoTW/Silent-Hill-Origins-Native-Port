// 0x282E90 DestroyRecordObject(obj): frees obj's buffer at +0x44 with RwFree when set, clears its record
// (0x283C08 FreeRecord2C), then gives obj back to the free list at 0x67E6F8 with RwFreeListFree. Returns 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x282E90, DestroyRecordObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t buffer = g.ld32(obj + 0x44u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
    {
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, rw_engine::kGlobals);
        setReg(ctx, 3, rwFree);
        call(rdram, ctx, runtime, rwFree);
    }
    call(rdram, ctx, runtime, 0x283C08u, {obj});
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, freeListFree);
    setReg(ctx, 6, 0x680000u);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(0x67E6F8u), obj});
    ret(ctx, 0);
}
