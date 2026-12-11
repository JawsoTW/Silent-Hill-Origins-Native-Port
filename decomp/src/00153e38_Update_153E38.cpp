// 0x153E38 Update_153E38(obj): only in game state 0x1B (world 0x339168 ->+0x150). With a pending value obj->+0x70:
// +0x6C = it and +0x78 += +0xA8 (returned). Otherwise, when +0xA4 is set, stops the sound handle at the word
// 0x6B43B8 (func_1FF460 (0x1FF460)(&{handle, 0}); not the "none" handle 0x701A70 or when handle->+0 is 0), then
// func_153238 (0x153238)(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x153E38, Update_153E38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    setReg(ctx, 5, 0x340000u);
    if (const uint32_t notState = g.ld32(g.ld32(0x339168u) + 0x150) ^ 0x1Bu; notState != 0)
        return ret(ctx, notState);
    if (const uint32_t pending = g.ld32(obj + 0x70); pending != 0)
    {
        const uint32_t time = g.ld32(obj + 0x78) + g.ld32(obj + 0xA8);
        g.st32(obj + 0x6C, pending);
        g.st32(obj + 0x78, time);
        return ret(ctx, time);
    }
    if (g.ld32(obj + 0xA4) != 0)
    {
        const uint32_t handle = g.ld32(0x6B43B8u);
        setReg(ctx, 5, handle);
        setReg(ctx, 4, 0x700000u);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x153238u);
    retVoid(ctx);
}
