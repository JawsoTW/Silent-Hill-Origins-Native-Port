// 0x2302C8 CloseResourceBuffer(): calls 0x22FD98, clears gp-0x7C04, frees the buffer at gp-0x7BF8 with RwFree
// unless gp-0x7BF4 says it is not owned (nonzero), then clears gp-0x7BF8, gp-0x7BF4, gp-0x7C00 and the byte at
// gp-0x7BFC. v0 as the last callee leaves it.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2302C8, CloseResourceBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x22FD98u);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t notOwned = g.ld32(gp - 0x7BF4u);
    setReg(ctx, 2, notOwned);
    g.st32(gp - 0x7C04u, 0);
    if (notOwned == 0)
    {
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 2, rwFree);
        call(rdram, ctx, runtime, rwFree, {g.ld32(gp - 0x7BF8u)});
    }
    g.st32(gp - 0x7BF8u, 0);
    g.st32(gp - 0x7BF4u, 0);
    g.st32(gp - 0x7C00u, 0);
    g.st8(gp - 0x7BFCu, 0);
    ctx->pc = reg(ctx, 31);
}
