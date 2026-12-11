// 0x173488 StopSlotSound_173488(obj, i): for the sound slot i of the 8-byte slots at obj + 0x70:
// func_1691F0 (0x1691F0)(4, 0x695A80, 0, the slot's handle ? handle->+0x14 : 0), then stops the handle (func_1FF460
// (0x1FF460)(&{handle, 0})) unless it is the "none" handle (the word at 0x701A70) or handle->+0 is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x173488, StopSlotSound_173488, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slot = obj + (arg(ctx, 1) << 3);
    const Frame frame(ctx, 0x40);
    {
        const uint32_t handle = g.ld32(slot + 0x70);
        setReg(ctx, 2, handle);
        call(rdram, ctx, runtime, 0x1691F0u, {4, 0x695A80u, 0, handle != 0 ? g.ld32(handle + 0x14) : 0u});
    }
    const uint32_t handle = g.ld32(slot + 0x70), none = g.ld32(0x701A70u);
    setReg(ctx, 2, slot);
    setReg(ctx, 5, handle);
    setReg(ctx, 3, none);
    setReg(ctx, 4, 0x700000u);
    if (handle != none)
    {
        setReg(ctx, 2, g.ld32(handle));
        setReg(ctx, 4, frame.at(0));
        if (g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
