// 0x14D180 SetMatrix_14D180(obj, m): when the model +8 is set and +0x150 is 0: the 0x40-byte matrix m is
// copied to +0x10 of the model's frame (obj->+8->+4), func_24B528 (0x24B528)(that) and func_2264B8 (0x2264B8)(frame),
// then {*0x6B4788, obj->+8} on the stack is sent to func_1FF460 (0x1FF460) unless the handle is the "none" handle
// *0x701A70 or its word +0 is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14D180, SetMatrix_14D180, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), m = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    if (g.ld32(obj + 8) == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x150));
    if (g.ld32(obj + 0x150) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t node = g.ld32(g.ld32(obj + 8) + 4);
    for (uint32_t i = 0; i < 0x40; i += 8)
        g.stu64(node + 0x10 + i, g.ldu64(m + i));
    setReg64(ctx, 7, g.ldu64(m + 0x30));
    setReg64(ctx, 8, g.ldu64(m + 0x38));
    call(rdram, ctx, runtime, 0x24B528u, {node + 0x10, 0, m});
    call(rdram, ctx, runtime, 0x2264B8u, {node});
    const uint32_t handle = g.ld32(0x6B4788u);
    const uint32_t model = g.ld32(obj + 8);
    setReg(ctx, 5, model);
    setReg(ctx, 2, g.ld32(0x701A70u));
    if (handle == g.ld32(0x701A70u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(handle));
    if (g.ld32(handle) != 0)
    {
        g.st32(frame.at(0), handle);
        g.st32(frame.at(4), model);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), model});
    }
    retVoid(ctx);
}
