// 0x19BBE8 StopOnMessage_19BBE8(obj, msg): when msg->+4 points at obj->+0x94: SetActiveNow (0x2E1E70)(obj->+0x40, 0)
// and stops the sound handle obj->+0x5C with func_1FF460 (0x1FF460)(&{handle, 0}) (not for the "none" handle at
// 0x701A70 or when handle->+0 is 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19BBE8, StopOnMessage_19BBE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const uint32_t ref = g.ld32(msg + 4);
    setReg(ctx, 3, ref);
    if (ref == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t id = g.ld32(obj + 0x94);
    setReg(ctx, 3, g.ld32(ref));
    setReg(ctx, 2, id);
    if (id != g.ld32(ref))
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(obj + 0x40), 0});
    const uint32_t handle = g.ld32(obj + 0x5C);
    setReg(ctx, 2, 0x700000u);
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
