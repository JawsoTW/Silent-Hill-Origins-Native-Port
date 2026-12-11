// 0x1B6AB8 NextName_1B6AB8(obj, out): like 0x1B69A0, but each round moves obj+0x260 on by one, and the name found
// (neither 0x69CA08 nor 0x69CA20) is returned with *out = its prefix index (obj+0x260 moved on once more). After
// 5 rounds (more while the last lookup of a round fails) it returns the last lookup, leaving *out alone.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B6AB8, NextName_1B6AB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    Frame f(ctx, 0x120);
    const uint32_t buf = f.at(0);
    const int32_t end = static_cast<int32_t>(g.ld32(obj + 0x260u)) + 5;
    uint32_t found = 0;
    for (;;)
    {
        for (uint32_t i = 0; i < 3; ++i)
        {
            call(rdram, ctx, runtime, 0x313F10u, {buf, 0x69CA00u, g.ld32(0x339290u + i * 4u), g.ld32(obj + 0x260u)});
            found = call(rdram, ctx, runtime, 0x1F3648u, {buf, 0});
            if (found == 0)
                continue;
            if (call(rdram, ctx, runtime, 0x3176A8u, {found, 0x69CA08u}) == 0)
                continue;
            if (call(rdram, ctx, runtime, 0x3176A8u, {found, 0x69CA20u}) == 0)
                continue;
            g.st32(out, i);
            const uint32_t next = g.ld32(obj + 0x260u) + 1u;
            setReg(ctx, 3, next);
            g.st32(obj + 0x260u, next);
            ret(ctx, found);
            return;
        }
        const uint32_t next = g.ld32(obj + 0x260u) + 1u;
        g.st32(obj + 0x260u, next);
        if (found != 0 && static_cast<int32_t>(next) >= end)
            break;
    }
    ret(ctx, found);
}
