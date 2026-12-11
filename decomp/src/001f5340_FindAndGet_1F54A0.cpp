// 0x1F5340 FindAndGet_1F54A0(table, name, a2, a3, t0): item = 0x1F4EE0(table, IdHash(name, -1), 1); if found,
// 0x1F54A0(table, item, a2, a3, t0). Returns item.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F5340, FindAndGet_1F54A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4), a1 = reg64(ctx, 5), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8);
    Frame f(ctx, 0x60);
    const int saved[5] = {20, 19, 18, 17, 16};
    for (int k = 0; k < 5; ++k)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[saved[k]], 16);
        g.st64(f.at(0x10u + 0x10u * k), q[0]);
        g.st64(f.at(0x18u + 0x10u * k), q[1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 4, a1);
    setReg(ctx, 5, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x197100u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg64(ctx, 4, a0);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1F4EE0u);
    const uint64_t item = reg64(ctx, 2);
    setReg64(ctx, 4, a0);
    if (item != 0)
    {
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        setReg64(ctx, 8, t0);
        setReg64(ctx, 5, item);
        call(rdram, ctx, runtime, 0x1F54A0u);
    }
    setReg64(ctx, 2, item);
    retVoid(ctx);
}
