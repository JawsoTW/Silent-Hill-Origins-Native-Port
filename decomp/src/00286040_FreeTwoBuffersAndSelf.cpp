// 0x286040 FreeTwoBuffersAndSelf(obj): frees obj's buffers at +0x14 and +0x10 with RwFree (each only when set,
// clearing it), then obj itself. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x286040, FreeTwoBuffersAndSelf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    for (const uint32_t offset : {0x14u, 0x10u})
    {
        const uint32_t buffer = g.ld32(obj + offset);
        setReg(ctx, 4, buffer);
        setReg(ctx, 3, rw_engine::kGlobals);
        if (buffer == 0)
            continue;
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, rwFree);
        call(rdram, ctx, runtime, rwFree);
        g.st32(obj + offset, 0);
    }
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree, {obj});
    ret(ctx, 1);
}
