// 0x1B8658 ResetDial_1B8658(obj): 0x1AEF80(obj), clears +0x2C4 (0x50 bytes, 0x3124F4), +0x330 = 0x216EA0(0); frees
// every node of the list +0x318 (count +0, head +4, tail +8; nodes +4 next, +8 previous) with 0x2022E0; looks up
// its six parts 0x1B25F0(+0x44, name) for the names +0x274..+0x288 into +0x28C/+0x290/+0x294/+0x298/+0x270/
// +0x29C; copies four of their positions to +0x2D0/+0x2E4/+0x2F8/+0x30C; +0x264 = 1; when +0x2A0 is set runs its
// methods +0x110/+0x114, +0x118/+0x11C and +0x120/+0x124.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B8658, ResetDial_1B8658, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t list = obj + 0x318u;
    call(rdram, ctx, runtime, 0x1AEF80u, {obj});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2C4u, 0, 0x50u});
    g.st32(obj + 0x330u, call(rdram, ctx, runtime, 0x216EA0u, {0}));
    while (g.ld32(list + 4u) != 0)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t next = g.ld32(node + 4u), prev = g.ld32(node + 8u);
        if (prev == 0)
            g.st32(list + 4u, next);
        else
            g.st32(prev + 4u, next);
        const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
        if (next2 == 0)
            g.st32(list + 8u, prev2);
        else
            g.st32(next2 + 8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
    static const uint16_t kNames[6] = {0x274, 0x278, 0x27C, 0x280, 0x284, 0x288};
    static const uint16_t kParts[6] = {0x28C, 0x290, 0x294, 0x298, 0x270, 0x29C};
    for (uint32_t k = 0; k < 6; ++k)
        g.st32(obj + kParts[k], call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + kNames[k])}));
    const uint32_t p0 = g.ld32(obj + 0x28Cu), p1 = g.ld32(obj + 0x290u);
    g.stf(obj + 0x2D0u, g.ldf(p0 + 4u));
    const uint32_t p2 = g.ld32(obj + 0x294u), p3 = g.ld32(obj + 0x298u);
    g.stf(obj + 0x2E4u, g.ldf(p1 + 4u));
    const uint32_t enabled = g.ld32(obj + 0x2A0u);
    g.stf(obj + 0x2F8u, g.ldf(p2));
    ctx->f[0] = g.ldf(p2);
    ctx->f[1] = g.ldf(p3);
    g.st32(obj + 0x264u, 1);
    g.stf(obj + 0x30Cu, ctx->f[1]);
    setReg(ctx, 3, p1);
    if (enabled == 0)
    {
        ret(ctx, p3);
        return;
    }
    setReg(ctx, 5, enabled);
    setReg(ctx, 6, 1);
    static const uint16_t kMethods[3] = {0x110, 0x118, 0x120};
    for (uint16_t m : kMethods)
    {
        const uint32_t vt = g.ld32(obj + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + m + 4u), {obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + m)))});
    }
    retVoid(ctx);
}
