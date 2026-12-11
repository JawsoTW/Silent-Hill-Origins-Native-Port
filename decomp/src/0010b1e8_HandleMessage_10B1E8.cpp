// 0x10B1E8 HandleMessage_10B1E8(obj, msg): the base handler func_13C2F0 (0x13C2F0)(obj, msg); for the message
// obj->+0x44: a sound request {obj->+0x54, the position func_13C330 (0x13C330)(obj)} on the stack is sent with the
// handle *0x6B42D8 (func_1FF460 (0x1FF460)({handle, &request})) and +0x58 = 1, returning 1; for the message obj->
// +0x4C: the same with the handle *0x6B42E0 and +0x58 = 0; each send skipped when the handle is the "none" handle
// *0x701A70 or its word +0 is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10B1E8, HandleMessage_10B1E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    const bool on = id == g.ld32(obj + 0x44);
    if (!on && id != g.ld32(obj + 0x4C))
    {
        setReg(ctx, 2, g.ld32(obj + 0x4C));
        retVoid(ctx);
        return;
    }
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
    g.st32(frame.at(0), g.ld32(obj + 0x54));
    const uint32_t handle = g.ld32(on ? 0x6B42D8u : 0x6B42E0u);
    g.stu64(frame.at(4), g.ldu64(pos));
    g.st32(frame.at(0xC), g.ld32(pos + 8));
    const uint32_t send = frame.at(on ? 0x10 : 0x20);
    g.st32(send, handle);
    g.st32(send + 4, frame.at(0));
    setReg(ctx, 2, pos);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {send});
    }
    g.st32(obj + 0x58, on ? 1u : 0u);
    if (on)
        setReg(ctx, 2, 1);
    retVoid(ctx);
}
