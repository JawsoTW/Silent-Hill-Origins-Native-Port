// 0x226248 NewImageObject(): allocates from the free list at the engine-globals offset in 0x6B3E88 (the RwFreeList
// alloc hook at 0x7310E0, hint 0x3000E) and initialises the new object with 0x226150. Returns it, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x226248, NewImageObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t list = g.ld32(g.ld32(0x6B3E88u) + rw_engine::kGlobals);
    setReg(ctx, 3, g.ld32(0x6B3E88u) + rw_engine::kGlobals);
    const uint32_t obj = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {list, 0x3000E});
    const uint64_t objv = reg64(ctx, 2);
    if (objv == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x226150u, {obj});
    setReg64(ctx, 2, objv);
    ctx->pc = reg(ctx, 31);
}
