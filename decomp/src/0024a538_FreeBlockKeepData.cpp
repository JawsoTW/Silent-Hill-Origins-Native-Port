// 0x24A538 FreeBlockKeepData(block): when block->keep (+4) is set, the data (+0) is handed back to the caller;
// otherwise the data is freed with RwFree (when set, clearing it) and NULL is handed back. The block itself is
// always freed with RwFree. Returns the kept data or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24A538, FreeBlockKeepData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t block = arg(ctx, 0);
    const uint32_t keep = g.ld32(block + 4u);
    setReg(ctx, 2, keep);
    uint32_t kept = 0;
    if (keep != 0)
        kept = g.ld32(block);
    else
    {
        const uint32_t data = g.ld32(block);
        setReg(ctx, 4, data);
        if (data != 0)
        {
            const uint32_t rwFree = g.ld32(rw_engine::kFree);
            setReg(ctx, 2, rw_engine::kGlobals);
            setReg(ctx, 3, rwFree);
            call(rdram, ctx, runtime, rwFree);
            g.st32(block, 0);
        }
    }
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree, {block});
    ret(ctx, kept);
}
