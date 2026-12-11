// 0x106930 StartTrack_106930(obj): unless the track index obj->+0x4BC is -1 or obj->+0x4B8 is already set:
// with t = obj + 4 + index * 0x78: func_27EBF0 (0x27EBF0)(t->+0x6C, t->+0x70), func_27F0A8 (0x27F0A8)(t->+0x6C),
// func_27F1C0 (0x27F1C0)(t->+0x6C, the callback 0x1062F0, obj), then obj->+0x4B8 = 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106930, StartTrack_106930, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t index = g.ld32(obj + 0x4BC);
    if (index == 0xFFFFFFFFu)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (g.ld32(obj + 0x4B8) != 0)
    {
        ret(ctx, g.ld32(obj + 0x4B8));
        return;
    }
    const uint32_t t = obj + index * 0x78 + 4;
    call(rdram, ctx, runtime, 0x27EBF0u, {g.ld32(t + 0x6C), g.ld32(t + 0x70)});
    call(rdram, ctx, runtime, 0x27F0A8u, {g.ld32(t + 0x6C)});
    call(rdram, ctx, runtime, 0x27F1C0u, {g.ld32(t + 0x6C), 0x1062F0u, obj});
    setReg(ctx, 3, 1);
    g.st32(obj + 0x4B8, 1);
    retVoid(ctx);
}
