// 0x130028 PlaceSound_130028(obj): finds the bone +0x14CC first when it is 0 (func_101A60 (0x101A60)(obj,
// func_101A20 (0x101A20)(obj, 0x1B)), giving up when none); builds a position on the stack from it (func_24B670
// (0x24B670)(buf, bone, obj->+0x40 + 0x10) and func_24B6F0 (0x24B6F0)(buf, buf)); then sends {obj->+0x14C4, buf} and
// {*0x6B4790, buf} to func_1FF460 (0x1FF460), each unless the handle is the "none" handle *0x701A70 or its word +0 is
// 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x130028, PlaceSound_130028, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    if (g.ld32(obj + 0x14CC) == 0)
    {
        const uint32_t r = call(rdram, ctx, runtime, 0x101A20u, {obj, 0x1B});
        const uint32_t bone = call(rdram, ctx, runtime, 0x101A60u, {obj, r});
        g.st32(obj + 0x14CC, bone);
        if (bone == 0)
        {
            retVoid(ctx);
            return;
        }
    }
    call(rdram, ctx, runtime, 0x24B670u, {frame.at(0), g.ld32(obj + 0x14CC), g.ld32(obj + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x24B6F0u, {frame.at(0), frame.at(0)});
    const uint32_t handle = g.ld32(obj + 0x14C4);
    g.st32(frame.at(0x40), handle);
    g.st32(frame.at(0x44), frame.at(0));
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x40)});
    setReg(ctx, 2, 0x6B0000u);
    const uint32_t handle2 = g.ld32(0x6B4790u);
    if (handle2 == g.ld32(0x701A70u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, frame.at(0x50));
    if (g.ld32(handle2) != 0)
    {
        g.st32(frame.at(0x50), handle2);
        g.st32(frame.at(0x54), frame.at(0));
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x50)});
    }
    retVoid(ctx);
}
