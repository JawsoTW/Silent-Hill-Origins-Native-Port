// 0x14C950 ReleasePart_14C950(obj, part): when part->+0 is set: func_14CA40 (0x14CA40)(obj, part, 0), the sound
// {*0x6B4770, part->+0} on the stack given to func_1FF460 (0x1FF460) unless the handle is the "none" handle *0x701A70
// or its word +0 is 0, func_250668 (0x250668)(part->+4) and +4 = 0 when that is set, func_2557E0 (0x2557E0)(part->
// +0); part->+0 = 0; when part->+0xC is set: func_1058A0 (0x1058A0)(it, 0), it is kept in obj's list at +0x15C (count
// +0x158) and +0xC = 0; part->+8 = 0; when part->+0x10 is set: func_190338 (0x190338)(*0x338B2C, it), freed
// (func_2022E0 (0x2022E0)) and +0x10 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14C950, ReleasePart_14C950, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), part = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    setReg(ctx, 2, g.ld32(part));
    if (g.ld32(part) != 0)
    {
        call(rdram, ctx, runtime, 0x14CA40u, {obj, part, 0});
        const uint32_t handle = g.ld32(0x6B4770u);
        const uint32_t first = g.ld32(part);
        setReg(ctx, 5, first);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), first);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), first});
        }
        if (g.ld32(part + 4) != 0)
        {
            call(rdram, ctx, runtime, 0x250668u, {g.ld32(part + 4)});
            g.st32(part + 4, 0);
        }
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(part)});
    }
    g.st32(part, 0);
    if (g.ld32(part + 0xC) != 0)
    {
        call(rdram, ctx, runtime, 0x1058A0u, {g.ld32(part + 0xC), 0});
        const uint32_t n = g.ld32(obj + 0x158);
        g.st32(obj + 0x15C + n * 4, g.ld32(part + 0xC));
        g.st32(obj + 0x158, g.ld32(obj + 0x158) + 1);
        g.st32(part + 0xC, 0);
        setReg(ctx, 2, obj + n * 4);
    }
    g.st32(part + 8, 0);
    if (g.ld32(part + 0x10) != 0)
    {
        call(rdram, ctx, runtime, 0x190338u, {g.ld32(0x338B2Cu), g.ld32(part + 0x10)});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(part + 0x10)});
        g.st32(part + 0x10, 0);
    }
    retVoid(ctx);
}
