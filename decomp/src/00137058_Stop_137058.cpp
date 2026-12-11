// 0x137058 Stop_137058(obj): func_126A70 (0x126A70)(obj), r = method 0x78 of obj's vtable at +0x34, the
// sound {*0x6B44C8, r} on the stack stopped with func_1FF460 (0x1FF460) unless the handle is the "none" handle
// *0x701A70 or its word +0 is 0, func_130028 (0x130028)(obj), func_13C308 (0x13C308)(obj, buffer A), method 0x208
// with (buffer B), then func_1885F8 (0x1885F8)(*0x338AC0, A, B)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137058, Stop_137058, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    call(rdram, ctx, runtime, 0x126A70u, {obj});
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
    call(rdram, ctx, runtime, 0x13C308u, {obj, frame.at(0x10)});
    const uint32_t vtable2 = g.ld32(obj + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x208));
    const uint32_t method2 = g.ld32(vtable2 + 0x20C);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {obj + delta2, frame.at(0x20)});
    call(rdram, ctx, runtime, 0x1885F8u, {g.ld32(0x338AC0u), frame.at(0x10), frame.at(0x20)});
    retVoid(ctx);
}
