// 0x14A140 Release_14A140(obj): func_17B138 (0x17B138)(*0x33870C, obj, obj->+0x74), func_17B0A8
// (0x17B0A8) with the same when +0x70 is set; then when the short +0x62 is above 0 the sound {obj->+0x5C, 0} on the
// stack is stopped (func_1FF460 (0x1FF460)) and when the short at 0x6BEEB6 is above 0 the sound {*0x6BEEB0, obj},
// each
// unless the handle is the "none" handle *0x701A70 or its word +0 is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14A140, Release_14A140, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x17B138u, {g.ld32(0x33870Cu), obj, g.ld32(obj + 0x74)});
    if (g.ld32(obj + 0x70) != 0)
        call(rdram, ctx, runtime, 0x17B0A8u, {g.ld32(0x33870Cu), obj, g.ld32(obj + 0x74)});
    setReg(ctx, 2, 0x700000u);
    if (static_cast<int16_t>(g.ld16(obj + 0x62)) > 0)
    {
        const uint32_t handle = g.ld32(obj + 0x5C);
        g.st32(frame.at(0), handle);
        g.st32(frame.at(4), 0);
        if (handle != g.ld32(0x701A70u))
        {
            setReg(ctx, 2, g.ld32(handle));
            if (g.ld32(handle) != 0)
                call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    setReg(ctx, 2, 0x700000u);
    if (static_cast<int16_t>(g.ld16(0x6BEEB6u)) <= 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t handle = g.ld32(0x6BEEB0u);
    g.st32(frame.at(4), obj);
    g.st32(frame.at(0), handle);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    retVoid(ctx);
}
