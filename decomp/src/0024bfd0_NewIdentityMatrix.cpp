// 0x24BFD0 NewIdentityMatrix(): allocates a matrix from the free list in the engine-globals word at the offset in
// 0x6B3F60 (the RwFreeList alloc hook, hint 0x3000D) and sets it to identity with flags (+0xC) 0x20003. Returns it,
// or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24BFD0, NewIdentityMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t list = g.ld32(g.ld32(0x6B3F60u) + rw_engine::kGlobals);
    setReg(ctx, 3, g.ld32(0x6B3F60u) + rw_engine::kGlobals);
    const uint32_t m = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {list, 0x3000D});
    const uint64_t mv = reg64(ctx, 2);
    if (mv == 0)
        return ret(ctx, 0);
    const uint32_t zero = 0, one = 0x3F800000u;
    g.st32(m + 0x30, zero);
    g.st32(m + 0x00, one);
    g.st32(m + 0x0C, 0x20003);
    g.st32(m + 0x28, one);
    g.st32(m + 0x14, one);
    g.st32(m + 0x10, zero);
    g.st32(m + 0x08, zero);
    g.st32(m + 0x04, zero);
    g.st32(m + 0x24, zero);
    g.st32(m + 0x20, zero);
    g.st32(m + 0x18, zero);
    g.st32(m + 0x38, zero);
    g.st32(m + 0x34, zero);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    setReg64(ctx, 3, mv);
    setReg64(ctx, 2, mv);
    ctx->pc = reg(ctx, 31);
}
