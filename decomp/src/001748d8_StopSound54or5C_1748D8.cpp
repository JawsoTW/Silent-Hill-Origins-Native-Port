// 0x1748D8 StopSound54or5C_1748D8(obj, which): stops the sound handle obj->+0x5C (which != 0) or obj->+0x54
// (which == 0) with func_1FF460 (0x1FF460)(&{handle, 0}); not for the "none" handle at 0x701A70 or when handle->+0
// is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1748D8, StopSound54or5C_1748D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    const uint32_t handle = g.ld32(obj + (reg64(ctx, 5) != 0 ? 0x5C : 0x54));
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 2, none);
    if (handle != none)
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
