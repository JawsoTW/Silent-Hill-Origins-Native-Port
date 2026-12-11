// 0x137230 StopSound_137230(obj): func_123028 (0x123028)(obj), r = method 0x78 of obj's vtable at +0x34,
// then the sound {*0x6B44C8, r} on the stack is stopped with func_1FF460 (0x1FF460) unless the handle is the "none"
// handle *0x701A70 or its word +0 is 0, then func_130028 (0x130028)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137230, StopSound_137230, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x123028u, {obj});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x78));
    const uint32_t method = g.ld32(vtable + 0x7C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t r = reg(ctx, 2);
    const uint32_t handle = g.ld32(0x6B44C8u);
    g.st32(frame.at(4), r);
    g.st32(frame.at(0), handle);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    call(rdram, ctx, runtime, 0x130028u, {obj});
    retVoid(ctx);
}
