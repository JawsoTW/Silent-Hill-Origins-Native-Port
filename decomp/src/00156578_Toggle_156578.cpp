// 0x156578 Toggle_156578(obj): stops the sound handle at 0x6B43E8, flips obj->+0x44 (0 <-> 1), then
// func_1565D8 (0x1565D8)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x156578, Toggle_156578, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t handle = g.ld32(0x6B43E8u);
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
    g.st32(obj + 0x44, g.ld32(obj + 0x44) == 0 ? 1u : 0u);
    call(rdram, ctx, runtime, 0x1565D8u, {obj});
    retVoid(ctx);
}
