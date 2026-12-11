// 0x222EA0 FreeDataIfOwned(block {data, owned}): frees data (memoryFuncs rwfree) when owned is set; returns block.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x222EA0, FreeDataIfOwned, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t block = arg(ctx, 0);
    const uint32_t owned = g.ld32(block + 4u);
    setReg(ctx, 2, owned);
    setReg(ctx, 3, 0x730000u);
    if (owned != 0)
    {
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {g.ld32(block)});
    }
    return ret(ctx, block);
}
