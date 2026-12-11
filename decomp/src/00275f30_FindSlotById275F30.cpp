// 0x275F30 FindSlotById275F30(id): searches the gp-0x784C records of 0x30 bytes at 0x705668 (the game's loop is
// unrolled four times) for one whose first word is id and returns its address. None: reports error 2 with 0x1B7
// (0x24A120 / 0x24A068) and returns NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x275F30, FindSlotById275F30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t id = arg(ctx, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(reg(ctx, 28) - 0x784Cu));
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t record = 0x705668u + static_cast<uint32_t>(i) * 0x30u;
        if (g.ld32(record) == id)
            return ret(ctx, record);
    }
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 0x1B7);
    setReg(ctx, 2, 0x1B7);
    call(rdram, ctx, runtime, 0x24A120u, {2u});
    g.st32(error + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
