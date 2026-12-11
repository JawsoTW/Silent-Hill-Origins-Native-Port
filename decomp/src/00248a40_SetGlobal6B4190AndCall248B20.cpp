// 0x248A40 SetGlobal6B4190AndCall248B20(obj, value): stores value at 0x6B4190, then 0x248B20(obj, value); returns obj
// when that gives non-zero, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x248A40, SetGlobal6B4190AndCall248B20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    g.st32(0x6B4190u, arg(ctx, 1));
    setReg(ctx, 1, 0x6B0000u);
    call(rdram, ctx, runtime, 0x248B20u);
    return ret(ctx, reg64(ctx, 2) != 0 ? obj : 0u);
}
