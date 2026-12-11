// 0x153450 StopSound_153450(obj): when obj->+0xA4 is set, stops one sound handle (func_1FF460 (0x1FF460)(&{handle,
// 0}); not the "none" handle 0x701A70 or when handle->+0 is 0): the word 0x6B43A8 when obj->+0x70 is 0 and +0x9C
// is set (which is cleared), else the word 0x6B43B0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x153450, StopSound_153450, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    if (g.ld32(obj + 0xA4) == 0)
        return ret(ctx, 0);
    uint32_t slot = 0x6B43B0u;
    if (g.ld32(obj + 0x70) == 0 && g.ld32(obj + 0x9C) != 0)
    {
        g.st32(obj + 0x9C, 0);
        slot = 0x6B43A8u;
    }
    const uint32_t handle = g.ld32(slot);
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
