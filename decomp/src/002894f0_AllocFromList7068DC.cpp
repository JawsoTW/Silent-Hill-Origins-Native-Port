// 0x2894F0 AllocFromList7068DC(): takes an entry from the free list at 0x7068DC (memoryFuncs rwmalloc-from-freelist,
// hint 0x301A3) and returns it.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2894F0, AllocFromList7068DC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t fn = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 6, 0x700000u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(0x7068DCu), 0x301A3u});
    ctx->pc = reg(ctx, 31);
}
