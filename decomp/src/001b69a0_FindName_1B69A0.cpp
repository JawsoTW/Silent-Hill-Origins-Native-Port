// 0x1B69A0 FindName_1B69A0(obj, out): up to 5 rounds (more while the last lookup of a round fails) of building the
// names 0x313F10(buf, 0x69CA00, prefix[i], obj+0x260) for the three prefixes at 0x339290 and looking each up with
// 0x1F3648(buf, 0); the first one found that is neither 0x69CA08 nor 0x69CA20 (0x3176A8 compares) gives *out = i
// and 1. Otherwise *out = 2 and 0. The rounds all build the same names: obj+0x260 is never moved on.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B69A0, FindName_1B69A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    Frame f(ctx, 0x130);
    const uint32_t buf = f.at(0);
    int32_t round = static_cast<int32_t>(g.ld32(obj + 0x260u));
    const int32_t end = round + 5;
    g.st32(f.at(0x80u), static_cast<uint32_t>(end));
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
            ret(ctx, 1);
            return;
        }
        ++round;
        if (found != 0 && round >= end)
            break;
    }
    setReg(ctx, 3, 2);
    g.st32(out, 2);
    ret(ctx, 0);
}
