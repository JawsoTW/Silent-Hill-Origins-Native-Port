// 0x22A4F8 Dispatch229F70Or229CF8(...): 0x229F70 when the engine block the offset at 0x6B3EA0 picks (0x730FC8 +
// offset) has its +0x1C set, else 0x229CF8; the arguments go through as given and the result comes back.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22A4F8, Dispatch229F70Or229CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t block = g.ld32(0x6B3EA0u) + rw_engine::kGlobals;
    const uint32_t mode = g.ld32(block + 0x1Cu);
    setReg(ctx, 2, block);
    setReg(ctx, 3, mode);
    call(rdram, ctx, runtime, mode != 0 ? 0x229F70u : 0x229CF8u);
    ctx->pc = reg(ctx, 31);
}
