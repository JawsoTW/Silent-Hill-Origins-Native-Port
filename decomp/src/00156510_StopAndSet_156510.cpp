// 0x156510 StopAndSet_156510(obj, x): stops the sound handle at 0x6B43E8, then returns func_155420
// (0x155420)(obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x156510, StopAndSet_156510, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), x = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t handle = g.ld32(0x6B43E8u);
    setReg(ctx, 2, g.ld32(0x701A70u));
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
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x155420u);
    retVoid(ctx);
}
