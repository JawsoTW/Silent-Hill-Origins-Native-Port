// 0x253270 CountWith253210(obj): counts the items 0x25CBC8(obj, 0x253210 CountCallback, &count) walks; with a NULL
// obj reports error 0x12A (code 0x80000016 via 0x24A120 / 0x24A068) and returns -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x253270, CountWith253210, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    if (reg64(ctx, 4) == 0)
    {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 0x12Au);
        setReg(ctx, 2, 0x12Au);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000016u});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0xFFFFFFFFu);
    }
    const uint32_t count = stackFrame.at(0x10);
    g.st32(count, 0);
    setReg(ctx, 5, 0x253210u);
    setReg(ctx, 6, count);
    call(rdram, ctx, runtime, 0x25CBC8u);
    return ret(ctx, g.ld32(count));
}
