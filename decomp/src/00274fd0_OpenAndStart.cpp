// 0x274FD0 OpenAndStart(obj, name): handle = 0x2738E0(obj, name, 1, 0, 0); if that gave none returns 0, otherwise
// calls obj's start function (+0x2C) with the handle (other registers as 0x2738E0 left them) and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x274FD0, OpenAndStart, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 6, 1);
    setReg64(ctx, 7, 0);
    setReg64(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x2738E0u);
    const uint64_t handle = reg64(ctx, 2);
    setReg64(ctx, 4, handle);
    if (handle == 0)
        return ret(ctx, 0);
    const uint32_t start = g.ld32(obj + 0x2Cu);
    setReg(ctx, 2, start);
    call(rdram, ctx, runtime, start);
    ret(ctx, 1);
}
