// 0x257918 DestroyCurrentSlot6B3FC0(x): for the object in the engine-globals word at the offset in 0x6B3FC0: calls
// 0x24C840(object, 0x2570C0 callback, 0) on it, frees it (0x24C418), decrements the counter at 0x6B3FC4 and clears
// the word. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x257918, DestroyCurrentSlot6B3FC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t x = reg64(ctx, 4);
    setReg(ctx, 2, g.ld32(0x6B3FC0u) + rw_engine::kGlobals);
    call(rdram, ctx, runtime, 0x24C840u, {g.ld32(g.ld32(0x6B3FC0u) + rw_engine::kGlobals), 0x2570C0u, 0});
    setReg(ctx, 3, g.ld32(0x6B3FC0u) + rw_engine::kGlobals);
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(g.ld32(0x6B3FC0u) + rw_engine::kGlobals)});
    const uint32_t count = g.ld32(0x6B3FC4u) - 1;
    const uint32_t slot = g.ld32(0x6B3FC0u) + rw_engine::kGlobals;
    g.st32(0x6B3FC4u, count);
    g.st32(slot, 0);
    setReg(ctx, 4, count);
    setReg(ctx, 3, slot);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
