// 0x1533A0 ToggleSound_1533A0(obj): when obj->+0xA4 is set: with +0x70 and +0x9C both 0 it sets +0x9C = 1 and stops
// the sound handle at the word 0x6B43A0, otherwise the one at 0x6B43B0 (func_1FF460 (0x1FF460)(&{handle, 0}); not
// the "none" handle 0x701A70 or when handle->+0 is 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1533A0, ToggleSound_1533A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    if (g.ld32(obj + 0xA4) == 0)
        return ret(ctx, 0);
    if (g.ld32(obj + 0x70) == 0 && g.ld32(obj + 0x9C) == 0)
    {
        g.st32(obj + 0x9C, 1);
        const uint32_t handle = g.ld32(0x6B43A0u), none = g.ld32(0x701A70u);
        setReg(ctx, 4, handle);
        if (handle == none)
            return ret(ctx, none);
        if (g.ld32(handle) == 0)
            return ret(ctx, 0);
        g.st32(frame.at(0), handle);
        g.st32(frame.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        return retVoid(ctx);
    }
    const uint32_t handle = g.ld32(0x6B43B0u);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, handle);
    if (handle == g.ld32(0x701A70u))
        return ret(ctx, 0x6B0000u);
    if (g.ld32(handle) == 0)
        return ret(ctx, 0);
    g.st32(frame.at(0), handle);
    g.st32(frame.at(4), 0);
    call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    retVoid(ctx);
}
