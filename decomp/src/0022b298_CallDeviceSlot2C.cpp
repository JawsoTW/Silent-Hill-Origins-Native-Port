// 0x22B298 CallDeviceSlot2C(...): calls the function at +0x2C of the engine block the offset at 0x6B3EA0 picks
// (0x730FC8 + offset), with the arguments as given; returns 1 when it gives non-zero.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22B298, CallDeviceSlot2C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t block = g.ld32(0x6B3EA0u) + rw_engine::kGlobals;
    const uint32_t fn = g.ld32(block + 0x2Cu);
    setReg(ctx, 3, block);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    return ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
