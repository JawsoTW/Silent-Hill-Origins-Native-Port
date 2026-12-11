// 0x137C40 StopSound_137C40(): when the object at 0x6B4238 has +0x1C, +0x18 and +0x44 set: the sound
// {*0x6B4608, 0} on the stack is stopped with func_1FF460 (0x1FF460) unless the handle is the "none" handle *0x701A70
// or its word +0 is 0, then func_1089B8 (0x1089B8)(the object)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137C40, StopSound_137C40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = 0x6B4238u;
    const Frame frame(ctx, 0x30);
    bool on = false;
    if (g.ld32(o + 0x1C) != 0 && g.ld32(o + 0x18) != 0)
        on = g.ld32(o + 0x44) != 0;
    if (!on)
    {
        setReg(ctx, 2, 0x6B0000u);
        retVoid(ctx);
        return;
    }
    const uint32_t handle = g.ld32(0x6B4608u);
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
    call(rdram, ctx, runtime, 0x1089B8u, {o});
    retVoid(ctx);
}
