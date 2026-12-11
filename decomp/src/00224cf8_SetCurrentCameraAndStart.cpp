// 0x224CF8 SetCurrentCameraAndStart(obj): stores obj at 0x730FC8, 0x2294C0(obj), then the engine function at
// 0x731014 (0x730FC8 + 0x4C)(0, obj, 0); when that worked 0x248AA8(obj) and returns obj, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x224CF8, SetCurrentCameraAndStart, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    g.st32(rw_engine::kGlobals, obj);
    call(rdram, ctx, runtime, 0x2294C0u);
    const uint32_t fn = g.ld32(rw_engine::kGlobals + 0x4Cu);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0, obj, 0});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x248AA8u, {obj});
    return ret(ctx, obj);
}
