// 0x19BCF8 Restart_19BCF8(obj, x): when obj->+0x38 is set: SetActiveNow (0x2E1E70)(obj->+0x40, 0) and stops the
// sound handle obj->+0x5C (func_1FF460 (0x1FF460)(&{handle, 0}); not for the "none" handle at 0x701A70 or when
// handle->+0 is 0). Then obj->+0x38 = func_1D9638 (0x1D9638)(x) and obj->+0x94 = func_1D96B8 (0x1D96B8)(x).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19BCF8, Restart_19BCF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    if (g.ld32(obj + 0x38) != 0)
    {
        call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(obj + 0x40), 0});
        const uint32_t handle = g.ld32(obj + 0x5C);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    setReg64(ctx, 4, x);
    const uint32_t a = call(rdram, ctx, runtime, 0x1D9638u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x38, a);
    const uint32_t b = call(rdram, ctx, runtime, 0x1D96B8u);
    g.st32(obj + 0x94, b);
    retVoid(ctx);
}
