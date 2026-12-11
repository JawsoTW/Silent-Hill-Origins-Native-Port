// 0x24A4C8 FreeBlockAndData(block): when block->data (+0) and block->owned (+8) are both set, frees data with RwFree
// and clears both; then frees block itself with RwFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24A4C8, FreeBlockAndData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t block = arg(ctx, 0);
    const uint32_t data = g.ld32(block);
    setReg(ctx, 4, data);
    if (data != 0)
    {
        const uint32_t owned = g.ld32(block + 8u);
        setReg(ctx, 2, owned);
        if (owned != 0)
        {
            const uint32_t rwFree = g.ld32(rw_engine::kFree);
            setReg(ctx, 2, rw_engine::kGlobals);
            setReg(ctx, 3, rwFree);
            call(rdram, ctx, runtime, rwFree);
            g.st32(block, 0);
            g.st32(block + 8u, 0);
        }
    }
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree, {block});
    ret(ctx, 1);
}
