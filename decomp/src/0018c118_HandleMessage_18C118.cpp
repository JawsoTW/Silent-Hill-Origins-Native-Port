// 0x18C118 HandleMessage_18C118(obj, msg): id obj->+0x44: stops the sound handle at the word 0x6B4488 (func_1FF460
// (0x1FF460)(&{handle, 0}); not the "none" handle 0x701A70 or when handle->+0 is 0) and func_18DBA8 (0x18DBA8)(the
// word 0x338B2C, obj->+0x50, obj->+0x4C, 1, 0); the id at the word 0x6BF898: when obj->+0x50 is set, +0x54 =
// func_18D538 (0x18D538)(the word 0x338B2C, it)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18C118, HandleMessage_18C118, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t id = g.ld32(arg(ctx, 1));
    setReg(ctx, 5, id);
    if (id == g.ld32(obj + 0x44))
    {
        const uint32_t handle = g.ld32(0x6B4488u);
        setReg(ctx, 4, 0x700000u);
        setReg(ctx, 5, handle);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
        call(rdram, ctx, runtime, 0x18DBA8u, {g.ld32(0x338B2Cu), g.ld32(obj + 0x50), g.ld32(obj + 0x4C), 1, 0});
        return retVoid(ctx);
    }
    if (id != g.ld32(0x6BF898u))
        return ret(ctx, 0x6C0000u);
    const uint32_t thing = g.ld32(obj + 0x50);
    setReg(ctx, 5, thing);
    if (thing == 0)
        return ret(ctx, 0x340000u);
    call(rdram, ctx, runtime, 0x18D538u, {g.ld32(0x338B2Cu)});
    g.st32(obj + 0x54, reg(ctx, 2));
    retVoid(ctx);
}
