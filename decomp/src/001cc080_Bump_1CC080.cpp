// 0x1CC080 Bump_1CC080(obj, i): counter i of the five at obj+0x274 gains 20 (0x1CC198(obj, i, 20, 0)); its neighbours
// gain 10 each (0x1CC198(obj, j, 10, 0)): both for i = 1-3, only counter 1 for i = 0 and only counter 3 for i = 4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CC080, Bump_1CC080, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    const uint64_t i64 = reg64(ctx, 5);
    const uint32_t counters = obj + 0x274u;
    auto bump = [&](uint32_t k, uint32_t by)
    {
        g.st32(counters + (k << 2), g.ld32(counters + (k << 2)) + by);
    };
    bump(i, 20u);
    setReg64(ctx, 5, i64); // passed on whole
    setReg(ctx, 6, 20u);
    setReg(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x1CC198u, {obj});
    if (i - 1u < 3u)
    {
        bump(i - 1u, 10u);
        bump(i + 1u, 10u);
        setReg(ctx, 8, counters + ((i + 1u) << 2));
        call(rdram, ctx, runtime, 0x1CC198u, {obj, i - 1u, 10u, 0});
        call(rdram, ctx, runtime, 0x1CC198u, {obj, i + 1u, 10u, 0});
    }
    else if (i64 == 0)
    {
        bump(1u, 10u);
        call(rdram, ctx, runtime, 0x1CC198u, {obj, 1, 10u, 0});
    }
    else
    {
        setReg(ctx, 2, 4);
        if (i64 == 4)
        {
            bump(3u, 10u);
            call(rdram, ctx, runtime, 0x1CC198u, {obj, 3, 10u, 0});
        }
    }
    retVoid(ctx);
}
