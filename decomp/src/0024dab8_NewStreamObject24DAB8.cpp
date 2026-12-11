// 0x24DAB8 NewStreamObject24DAB8(a, b, c): allocates an object from the free list in the engine-globals word at the
// offset in 0x6B3F70 (RwFreeList alloc hook, hint 0x30404) and opens it with 0x24D440(object, 1, a, b, c) (even
// when the allocation failed). Returns the object, or, when opening failed, gives it back to the free list and
// returns NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24DAB8, NewStreamObject24DAB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60);
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    const uint32_t slot = g.ld32(0x6B3F70u) + rw_engine::kGlobals;
    setReg(ctx, 3, slot);
    const uint32_t fn = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 2, fn);
    const uint64_t objv = (call(rdram, ctx, runtime, fn, {g.ld32(slot), 0x30404}), reg64(ctx, 2));
    const uint32_t obj = static_cast<uint32_t>(objv);
    call(rdram, ctx, runtime, 0x24D440u, {obj, 1, a, b, c});
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 2, objv);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t slot2 = g.ld32(0x6B3F70u) + rw_engine::kGlobals;
    setReg(ctx, 3, slot2);
    const uint32_t freeFn = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 2, freeFn);
    call(rdram, ctx, runtime, freeFn, {g.ld32(slot2), obj});
    ret(ctx, 0);
}
