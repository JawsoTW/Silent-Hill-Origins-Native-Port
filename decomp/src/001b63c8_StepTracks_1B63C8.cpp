// 0x1B63C8 StepTracks_1B63C8(obj, f12 = dt): steps every track of the chain *(obj +0x290) (next +4, data +0) with
// 0x1B4078(data +0x24, data +0x14, f12 = dt, f13 = +0x2C, f14 = +0x28, f15 = +0xC, f16 = +8), counting them in
// +0x2A4. When any track finished (returned 0), drops the first node of the list +0x28C (the search compares a
// node's +0 with itself, so it always takes the first): unlinks it, frees it (0x2022E0) and returns the new count.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B63C8, StepTracks_1B63C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    Frame f(ctx, 0x60);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
        g.stf(f.at(0x50u), ctx->f[20]);
    }
    bool finished = false;
    g.st32(obj + 0x2A4u, 0);
    for (uint32_t t = g.ld32(obj + 0x290u); t != 0; t = g.ld32(t + 4u))
    {
        const uint32_t data = g.ld32(t);
        ctx->f[12] = dt;
        ctx->f[13] = g.ldf(data + 0x2Cu);
        ctx->f[14] = g.ldf(data + 0x28u);
        ctx->f[15] = g.ldf(data + 0xCu);
        ctx->f[16] = g.ldf(data + 8u);
        const uint32_t r = call(rdram, ctx, runtime, 0x1B4078u, {data + 0x24u, data + 0x14u});
        g.st32(obj + 0x2A4u, g.ld32(obj + 0x2A4u) + 1u);
        if (r == 0)
            finished = true;
    }
    if (!finished)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t list = obj + 0x28Cu;
    uint32_t node = g.ld32(list + 4u);
    while (node != 0 && g.ld32(node) != g.ld32(node)) // PS2 quirk kept: always true, so the first node is taken
        node = g.ld32(node + 4u);
    if (node == 0)
    {
        retVoid(ctx);
        return;
    }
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
    const uint32_t count = g.ld32(list) - 1u;
    g.st32(list, count);
    ret(ctx, count);
}
