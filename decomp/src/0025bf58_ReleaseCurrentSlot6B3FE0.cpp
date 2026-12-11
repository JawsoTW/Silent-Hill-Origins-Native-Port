// 0x25BF58 ReleaseCurrentSlot6B3FE0(x): if the engine-globals word at the offset in 0x6B3FE0 is set, frees it
// (0x24C418) and clears it; then calls 0x25EEB8 and decrements the counter at 0x6B3FE4. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25BF58, ReleaseCurrentSlot6B3FE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t obj = g.ld32(g.ld32(0x6B3FE0u) + rw_engine::kGlobals);
    setReg(ctx, 4, obj);
    if (obj != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u);
        g.st32(g.ld32(0x6B3FE0u) + rw_engine::kGlobals, 0);
    }
    call(rdram, ctx, runtime, 0x25EEB8u);
    g.st32(0x6B3FE4u, g.ld32(0x6B3FE4u) - 1);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
