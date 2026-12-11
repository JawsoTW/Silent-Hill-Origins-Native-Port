// 0x16F4C8 StopOnMessage_16F4C8(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj); when msg->+0 is the id in the word
// 0x6F8880: stops the sound handle obj->+0x44 (func_1FF460 (0x1FF460)(&{handle, 0}), not for the "none" handle at
// 0x701A70 or when handle->+0 is 0) and takes obj + 0x38 off that list (func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16F4C8, StopOnMessage_16F4C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(0x6F8880u);
    setReg(ctx, 2, id);
    if (g.ld32(msg) != id)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t handle = g.ld32(obj + 0x44);
    g.st32(frame.at(0), handle);
    g.st32(frame.at(4), 0);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    retVoid(ctx);
}
