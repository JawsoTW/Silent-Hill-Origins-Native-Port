// 0x169FB8 Stop_169FB8(obj): logs VarArgsStub16A060 (0x16A060)(0x694410, 0); when obj->+0x52 (int16) > 0 it stops
// the sound handle obj->+0x4C (func_1FF460 (0x1FF460)(&{handle, 0}); not the "none" handle 0x701A70 or when
// handle->+0 is 0) and logs VarArgsStub1691F0 (0x1691F0)(4, 0x694430, 0, handle ? handle->+0x14 : 0); then +0x60 = 0
// (and +0x68 = 0 when +0x64 is set)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x169FB8, Stop_169FB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x16A060u, {0x694410u, 0});
    if (static_cast<int16_t>(g.ld16(obj + 0x52)) > 0)
    {
        const uint32_t handle = g.ld32(obj + 0x4C);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
        const uint32_t now = g.ld32(obj + 0x4C);
        call(rdram, ctx, runtime, 0x1691F0u, {4, 0x694430u, 0, now != 0 ? g.ld32(now + 0x14) : 0u});
    }
    const uint32_t flag = g.ld32(obj + 0x64);
    if (flag != 0)
        g.st32(obj + 0x68, 0);
    g.st32(obj + 0x60, 0);
    ret(ctx, flag);
}
