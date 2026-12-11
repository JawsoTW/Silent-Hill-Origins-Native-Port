// 0x126098 Aim_126098(obj, x): when obj->+0xEAC is set: the vector func_24B670 (0x24B670)(&v, func_101A60
// (0x101A60)(obj, obj->+0x210), obj->+0x40 + 0x10) goes to func_166828 (0x166828)(obj->+0xEAC, &v) with x, and
// obj->+0xEB0 = 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126098, Aim_126098, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float x = farg(ctx, 0);
    if (g.ld32(obj + 0xEAC) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x70);
    const uint32_t r = call(rdram, ctx, runtime, 0x101A60u, {obj, g.ld32(obj + 0x210)});
    call(rdram, ctx, runtime, 0x24B670u, {frame.at(0), r, g.ld32(obj + 0x40) + 0x10});
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x166828u, {g.ld32(obj + 0xEAC), frame.at(0)});
    g.st32(obj + 0xEB0, 1);
    ret(ctx, 1);
}
