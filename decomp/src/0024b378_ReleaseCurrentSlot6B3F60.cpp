// 0x24B378 ReleaseCurrentSlot6B3F60(x): if the engine-globals word at the offset in 0x6B3F60 is set, frees it
// (0x24C418) and clears it; then decrements the counter at 0x6B3F64. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24B378, ReleaseCurrentSlot6B3F60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t slot = g.ld32(0x6B3F60u) + rw_engine::kGlobals;
    const uint32_t obj = g.ld32(slot);
    if (obj != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {obj});
        g.st32(g.ld32(0x6B3F60u) + rw_engine::kGlobals, 0);
    }
    g.st32(0x6B3F64u, g.ld32(0x6B3F64u) - 1);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
