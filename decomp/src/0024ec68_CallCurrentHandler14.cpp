// 0x24EC68 CallCurrentHandler14(x): calls the function in slot +0x14 of the handler block (RwEngineInstance + the
// offset in 0x6B3F80) with x, and returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24EC68, CallCurrentHandler14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    const uint32_t block = g.ld32(0x6B3F80u) + rw_engine::kGlobals;
    setReg(ctx, 3, block);
    call(rdram, ctx, runtime, g.ld32(block + 0x14u));
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
