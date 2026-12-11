// 0x141ED0 Enter_141ED0(obj): func_1401E0 (0x1401E0)(obj); unless *0x338474 or *0x338478 is set: +0x9C =
// 1 and method 0x40 of obj's vtable at +0x34 with (0); then for the message obj->+0x54 == *0x6B46F8 the sound
// {*0x6B4708, 0} on the stack is stopped with func_1FF460 (0x1FF460) unless the handle is the "none" handle
// *0x701A70 or its word +0 is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x141ED0, Enter_141ED0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x1401E0u, {obj});
    const bool busy = g.ld32(0x338474u) != 0 || g.ld32(0x338478u) != 0;
    if (!busy)
    {
        g.st32(obj + 0x9C, 1);
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
        const uint32_t method = g.ld32(vtable + 0x44);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta, 0});
    }
    setReg(ctx, 2, 0x6B0000u);
    if (g.ld32(obj + 0x54) != g.ld32(0x6B46F8u))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t handle = g.ld32(0x6B4708u);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
