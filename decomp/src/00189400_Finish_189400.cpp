// 0x189400 Finish_189400(obj): asks obj's virtual method at vtable +0x30 slot 0x28 (int16 delta at +0x28, method at
// +0x2C); when it says yes: stops the sound handle +0x94 (func_1FF460 (0x1FF460)(&{handle, 0}); not the "none"
// handle 0x701A70 or when handle->+0 is 0) and, when +0xAC is set, func_190758 (0x190758)(the word 0x338B2C,
// obj->+0xA8) and logs VarArgsStub1691F0 (0x1691F0)(5, 0x698B70, 0, obj->+0x9C). Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189400, Finish_189400, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t vtable = g.ld32(obj + 0x30);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x28));
    const uint32_t method = g.ld32(vtable + 0x2C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    setReg(ctx, 4, obj + delta);
    call(rdram, ctx, runtime, method);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t handle = g.ld32(obj + 0x94);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(frame.at(0), handle);
        g.st32(frame.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    if (g.ld32(obj + 0xAC) != 0)
    {
        call(rdram, ctx, runtime, 0x190758u, {g.ld32(0x338B2Cu), g.ld32(obj + 0xA8)});
        call(rdram, ctx, runtime, 0x1691F0u, {5, 0x698B70u, 0, g.ld32(obj + 0x9C)});
    }
    ret(ctx, 0);
}
