// 0x24CCC0 CloseModule6B4198(x): calls 0x24D038, then, if the engine-globals block at the offset in 0x6B4198 has
// an object at +0xC, destroys it (0x24EE00), frees it with the engine's free hook (0x7310D4) and clears the word.
// Decrements the counter at 0x6B419C. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24CCC0, CloseModule6B4198, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x24D038u);
    const uint32_t object = g.ld32(g.ld32(0x6B4198u) + rw_engine::kGlobals + 0xC);
    setReg(ctx, 2, 0x730000);
    if (object != 0)
    {
        call(rdram, ctx, runtime, 0x24EE00u, {object});
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, g.ld32(0x6B4198u) + rw_engine::kGlobals);
        call(rdram, ctx, runtime, fn, {g.ld32(g.ld32(0x6B4198u) + rw_engine::kGlobals + 0xC), fn});
        g.st32(g.ld32(0x6B4198u) + rw_engine::kGlobals + 0xC, 0);
    }
    g.st32(0x6B419Cu, g.ld32(0x6B419Cu) - 1);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
