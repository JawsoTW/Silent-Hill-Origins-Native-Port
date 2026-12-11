// 0x276200 FreeAndReturn1(block): frees the block (memoryFuncs rwfree) and returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x276200, FreeAndReturn1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 3, 0x730000u);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree));
    return ret(ctx, 1);
}
