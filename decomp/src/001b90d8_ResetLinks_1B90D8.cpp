// 0x1B90D8 ResetLinks_1B90D8(obj): clears +0x20, unlinks and frees (0x2022E0) every node of the list at +0x318
// (count +0, first +4, last +8; node next +4, prev +8), copies the four rest values +0x2D0, +0x2E4, +0x2F8, +0x30C
// into its parts (*(+0x28C) +4, *(+0x290) +4, *(+0x294), *(+0x298)) and stops the sound +0x2A4 (0x228388, then
// +0x2A4 = 0). The function list runs this entry on into the next functions; only this first function is written
// here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B90D8, ResetLinks_1B90D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), q[2]);
        g.st64(f.at(0x18u), q[3]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    const uint32_t list = obj + 0x318u;
    g.st32(obj + 0x20u, 0);
    while (g.ld32(list + 4u) != 0)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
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
    g.st32(g.ld32(obj + 0x28Cu) + 4u, g.ld32(obj + 0x2D0u));
    g.st32(g.ld32(obj + 0x290u) + 4u, g.ld32(obj + 0x2E4u));
    g.st32(g.ld32(obj + 0x294u), g.ld32(obj + 0x2F8u));
    g.st32(g.ld32(obj + 0x298u), g.ld32(obj + 0x30Cu));
    ctx->f[0] = g.ldf(obj + 0x30Cu);
    setReg(ctx, 2, g.ld32(obj + 0x294u));
    if (g.ld32(obj + 0x2A4u) != 0)
    {
        call(rdram, ctx, runtime, 0x228388u, {g.ld32(obj + 0x2A4u)});
        g.st32(obj + 0x2A4u, 0);
    }
    retVoid(ctx);
}
