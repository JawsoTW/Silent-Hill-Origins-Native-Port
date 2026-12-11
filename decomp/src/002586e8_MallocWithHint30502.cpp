// 0x2586E8 MallocWithHint30502(size): allocates through memoryFuncs rwmalloc with the hint 0x30502 and returns
// what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2586E8, MallocWithHint30502, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 5, 0x30502u);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc));
    ctx->pc = reg(ctx, 31);
}
