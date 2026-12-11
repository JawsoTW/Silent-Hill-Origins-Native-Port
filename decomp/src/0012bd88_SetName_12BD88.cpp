// 0x12BD88 SetName_12BD88(obj, name): func_12B7A8 (0x12B7A8)(obj, name), the position func_13C330
// (0x13C330)(obj + 0x40) copied (through the stack) to 0x6BF0B0; then when name matches 0x68D000 (func_1971A0
// (0x1971A0)) the sound *0x6BF0C0, else when it matches 0x68D010 the sound *0x6BF0C8, is sent {handle, 0} on the
// stack (func_1FF460 (0x1FF460)) unless the handle is the "none" handle *0x701A70 or its word +0 is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12BD88, SetName_12BD88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x12B7A8u, {obj, name});
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj + 0x40});
    g.stu64(frame.at(0), g.ldu64(pos));
    g.st32(frame.at(8), g.ld32(pos + 8));
    g.stu64(0x6BF0B0u, g.ldu64(frame.at(0)));
    g.st32(0x6BF0B8u, g.ld32(frame.at(8)));
    setReg(ctx, 6, g.ld32(frame.at(8)));
    setReg(ctx, 8, 0x6BF0B0u);
    uint32_t at = 0;
    if (call(rdram, ctx, runtime, 0x1971A0u, {name, 0x68D000u}) != 0)
        at = 0x6BF0C0u;
    else if (call(rdram, ctx, runtime, 0x1971A0u, {name, 0x68D010u}) != 0)
        at = 0x6BF0C8u;
    setReg(ctx, 2, 0x6C0000u);
    if (at == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t handle = g.ld32(at);
    if (handle == g.ld32(0x701A70u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, frame.at(0x10));
    if (g.ld32(handle) != 0)
    {
        g.st32(frame.at(0x10), handle);
        g.st32(frame.at(0x14), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
