// 0x15E600 StartList_15E600(obj, a, b): a zeroed 0x20-byte setup on the stack (memset (0x3124F4)) with the
// callbacks 0x15E210 / 0x15E180 at +0 / +4 and b at +0x1C; list = StartOrGetList_165AB8 (0x165AB8)(the word
// 0x338668, a, obj->+0xC, &setup, 0, 0); when list->+0x20 is set, SetSlotByte (0x165718)(the word 0x338668,
// list->+0, 0); returns list->+0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15E600, StartList_15E600, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t a = reg64(ctx, 5), b = reg64(ctx, 6);
    const Frame frame(ctx, 0x70);
    const uint32_t setup = frame.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {setup, 0, 0x20});
    const uint32_t owner = g.ld32(0x338668u);
    g.st32(setup, 0x15E210u);
    g.st32(setup + 4, 0x15E180u);
    g.st32(setup + 0x1C, static_cast<uint32_t>(b));
    setReg(ctx, 4, owner);
    setReg64(ctx, 5, a);
    setReg(ctx, 6, g.ld32(obj + 0xC));
    setReg(ctx, 7, setup);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    call(rdram, ctx, runtime, 0x165AB8u);
    const uint32_t list = reg(ctx, 2);
    setReg(ctx, 4, owner);
    if (g.ld32(list + 0x20) != 0)
        call(rdram, ctx, runtime, 0x165718u, {owner, g.ld32(list), 0});
    ret(ctx, g.ld32(list));
}
