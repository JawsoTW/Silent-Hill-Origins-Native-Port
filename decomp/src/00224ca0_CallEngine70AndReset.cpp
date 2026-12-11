// 0x224CA0 CallEngine70AndReset(obj): the engine function at 0x731038 (0x730FC8 + 0x70)(0, obj, 0); when it worked
// clears the word at 0x730FC8 and returns obj, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x224CA0, CallEngine70AndReset, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t fn = g.ld32(rw_engine::kGlobals + 0x70u);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0, obj, 0});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    g.st32(rw_engine::kGlobals, 0);
    return ret(ctx, obj);
}
