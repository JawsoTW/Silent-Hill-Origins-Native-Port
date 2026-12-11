// 0x1AE070 Destroy_1AE070(obj, free): 0x1AE268(obj, obj+0x30) and 0x1AE2A0(obj); obj leaves the list at 0x6F8610
// {count, head, tail} (node: +0 next, +4 prev); an empty list clears *0x3390D8; with bit 0 of free, obj is freed.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE070, Destroy_1AE070, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t freeIt = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1AE268u, {obj, obj + 0x30u});
    call(rdram, ctx, runtime, 0x1AE2A0u, {obj});
    constexpr uint32_t kList = 0x6F8610u;
    setReg(ctx, 5, 0x700000u);
    setReg(ctx, 4, kList);
    if (obj != 0)
    {
        const uint32_t prev = g.ld32(obj + 4u), next = g.ld32(obj);
        if (prev == 0)
            g.st32(kList + 4u, next);
        else
            g.st32(prev, next);
        const uint32_t next2 = g.ld32(obj), prev2 = g.ld32(obj + 4u);
        if (next2 == 0)
            g.st32(kList + 8u, prev2);
        else
            g.st32(next2 + 4u, prev2);
        g.st32(kList, g.ld32(kList) - 1u);
    }
    setReg(ctx, 3, g.ld32(kList + 4u));
    if (g.ld32(kList + 4u) == 0)
        g.st32(0x3390D8u, 0);
    setReg(ctx, 2, static_cast<uint32_t>(freeIt & 1u));
    if (freeIt & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
