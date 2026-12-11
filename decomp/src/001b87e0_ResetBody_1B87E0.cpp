// 0x1B87E0 ResetBody_1B87E0(obj): clears +0x314, passes the four floats +0 .. +0xC (copied through the stack) to
// 0x1B3680(&a, &b, &c, &d), asks the object's virtual +0x108 (table +0x258, this offset +0x108, function +0x10C) for
// a value f0 and creates +0x328 = 0x217510(+0x330, +0x26C, those four, f12 = f0) (+0x32C = 0). Then unlinks and
// frees (0x2022E0) every node of the list at +0x318. Returns 0. The function list runs this entry on into the next
// functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B87E0, ResetBody_1B87E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x40u), q[0]);
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    g.st32(obj + 0x314u, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0x10u), 0, 0x10u});
    for (uint32_t k = 0; k < 4; ++k)
        g.st32(f.at(0x10u + k * 4u), g.ld32(obj + k * 4u));
    g.st64(f.at(0), g.ld64(f.at(0x10u)));
    g.st64(f.at(8u), g.ld64(f.at(0x18u)));
    call(rdram, ctx, runtime, 0x1B3680u, {f.at(0), f.at(4u), f.at(8u), f.at(0xCu)});
    const uint32_t table = g.ld32(obj + 0x258u);
    const uint32_t self = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0x108u))));
    call(rdram, ctx, runtime, g.ld32(table + 0x10Cu), {self});
    ctx->f[12] = ctx->f[0];
    g.st32(obj + 0x328u, call(rdram, ctx, runtime, 0x217510u, {g.ld32(obj + 0x330u), g.ld32(obj + 0x26Cu), f.at(0)}));
    g.st32(obj + 0x32Cu, 0);
    const uint32_t list = obj + 0x318u;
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
    ret(ctx, 0);
}
