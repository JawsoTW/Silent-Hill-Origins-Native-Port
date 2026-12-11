// 0x17C4C8 Finish_17C4C8(obj): for an obj that is set up (+0x11C), on (+0xE8) and active (+0xE4): without +0x114 it
// stops everything on 0x3382F0 (StopAll_10C278 (0x10C278)), stops its sound (StopSoundWith_10FA40 (0x10FA40)(+0x16C,
// GetPart40 (0x13C330)(obj))) and hands its results to the list at 0x33870C (func_179FF8 (0x179FF8)(list, +0xF0,
// +0xF4, +0x110, obj + 0x138, obj + 0x14C, obj + 0x160)); with it, func_17A538 (0x17A538)(list, 0). Then +0x168 (if
// set) goes to Send15_17B2F0 (0x17B2F0)(list, it), the sound handle +0x108 is stopped ({handle, 0} to NotifyAndRelease
// (0x1FF460) unless null or empty) and +0x118 = 1. Returns 1, or 0 when it did nothing.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17C4C8, Finish_17C4C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    if (g.ld32(obj + 0x11C) == 0 || g.ld32(obj + 0xE8) == 0 || g.ld32(obj + 0xE4) == 0)
        return ret(ctx, 0u);
    if (g.ld32(obj + 0x114) == 0)
    {
        call(rdram, ctx, runtime, 0x10C278u, {g.ld32(0x3382F0u)});
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x13C330u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg(ctx, 4, g.ld32(obj + 0x16C));
        call(rdram, ctx, runtime, 0x10FA40u);
        call(rdram, ctx, runtime, 0x179FF8u,
             {g.ld32(0x33870Cu), g.ld32(obj + 0xF0), g.ld32(obj + 0xF4), g.ld32(obj + 0x110), obj + 0x138, obj + 0x14C,
              obj + 0x160});
    }
    else
    {
        call(rdram, ctx, runtime, 0x17A538u, {g.ld32(0x33870Cu), 0});
    }
    if (const uint32_t message = g.ld32(obj + 0x168); message != 0)
        call(rdram, ctx, runtime, 0x17B2F0u, {g.ld32(0x33870Cu), message});
    const uint32_t handle = g.ld32(obj + 0x108);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        const uint32_t pair = frame.at(0);
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    g.st32(obj + 0x118, 1);
    ret(ctx, 1u);
}
