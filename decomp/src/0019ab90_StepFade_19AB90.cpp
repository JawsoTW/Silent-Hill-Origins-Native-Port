// 0x19AB90 StepFade_19AB90(obj): level = Addr_339DD8 (0x1D9928)(); mode obj->+0xA4: 1 steps the level towards -1000,
// 2 towards obj->+0xB0 (StepToward339DD8 (0x1D9508)(target, obj->+0x90)); when it got there the mode ends (+0xA4 =
// 0) and the sound handle +0xA8 is stopped (func_1FF460 (0x1FF460)(&{handle, 0}); not the "none" handle 0x701A70 or
// when handle->+0 is 0). Either way obj->+0x44 = the level's current value. Other modes do nothing.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19AB90, StepFade_19AB90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x1D9928u);
    const uint32_t level = reg(ctx, 2);
    const int32_t mode = static_cast<int32_t>(g.ld32(obj + 0xA4));
    uint32_t target;
    if (mode == 1)
        target = 0xFFFFFC18u; // -1000
    else if (mode < 2)
        return ret(ctx, 1);
    else if (mode == 2)
        target = g.ld32(obj + 0xB0);
    else
        return ret(ctx, 2);
    call(rdram, ctx, runtime, 0x1D9508u, {target, g.ld32(obj + 0x90)});
    if (reg64(ctx, 2) != 0)
    {
        g.st32(obj + 0xA4, 0);
        const uint32_t handle = g.ld32(obj + 0xA8);
        setReg(ctx, 4, handle);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    const uint32_t value = g.ld32(level);
    g.st32(obj + 0x44, value);
    ret(ctx, value);
}
