// 0x253210 CountCallback(obj, counter): an iteration callback: counts *counter up and returns obj; with a NULL obj
// or counter it reports error 0x12A (code 0x80000016 via 0x24A120, the error block on the stack to 0x24A068) and
// returns NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x253210, CountCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0), counter = arg(ctx, 1);
    if (reg64(ctx, 4) != 0 && reg64(ctx, 5) != 0)
    {
        const uint32_t count = g.ld32(counter) + 1u;
        setReg(ctx, 3, count);
        g.st32(counter, count);
        return ret(ctx, obj);
    }
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 0x12Au);
    setReg(ctx, 2, 0x12Au);
    call(rdram, ctx, runtime, 0x24A120u, {0x80000016u});
    g.st32(error + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
