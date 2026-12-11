// 0x255728 NewWorldSectorLists(): allocates a 0x28-byte object from the free list at +4 of the engine-globals
// block at the offset in 0x6B3FA8 (RwFreeList alloc hook, hint 0x30010). Sets type byte 2, clears the other header
// bytes and +4 / +0x20 / +0x24, makes the three list heads at +8, +0x10 and +0x18 empty, calls 0x255708(object, 0,
// object + 0x10, object + 0x18) and 0x24E560(0x5C11F8, object). Returns it, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x255728, NewWorldSectorLists, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t slot = g.ld32(0x6B3FA8u) + rw_engine::kGlobals;
    setReg(ctx, 3, slot);
    const uint32_t fn = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(slot + 4), 0x30010});
    const uint64_t objv = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objv);
    setReg(ctx, 3, obj + 8);
    if (objv == 0)
        return ret(ctx, 0);
    g.st8(obj + 1, 0);
    g.st8(obj + 2, 0);
    g.st8(obj + 3, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0xC, obj + 8);
    g.st32(obj + 0x14, obj + 0x10);
    g.st32(obj + 0x1C, obj + 0x18);
    g.st32(obj + 8, obj + 8);
    g.st32(obj + 0x10, obj + 0x10);
    g.st32(obj + 0x18, obj + 0x18);
    g.st8(obj, 2);
    setReg(ctx, 2, 2);
    call(rdram, ctx, runtime, 0x255708u, {obj, 0, obj + 0x10, obj + 0x18});
    call(rdram, ctx, runtime, 0x24E560u, {0x5C11F8u, obj});
    setReg64(ctx, 2, objv);
    ctx->pc = reg(ctx, 31);
}
