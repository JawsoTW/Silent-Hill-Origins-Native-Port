// 0x1F53D0 FindInChainAndGet_1F54A0(table, key, a2, a3, t0): item = table itself when its key (+0x10) is key (whole
// register), else the first 0x1F4EE0(table, key, 0) non-zero along the chain at table+4 (each link: {table, next});
// if found, 0x1F54A0(table, item, a2, a3, t0). Returns item. (0x80-byte frame: return address +0, s6..s0 at
// +0x10..+0x70.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F53D0, FindInChainAndGet_1F54A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t table = reg64(ctx, 4), key = reg64(ctx, 5), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8);
    const uint32_t t = static_cast<uint32_t>(table);
    Frame f(ctx, 0x80);
    const int saved[7] = {22, 21, 20, 19, 18, 17, 16};
    for (int k = 0; k < 7; ++k)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[saved[k]], 16);
        g.st64(f.at(0x10u + 0x10u * k), q[0]);
        g.st64(f.at(0x18u + 0x10u * k), q[1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));
    uint64_t item = (sext(g.ld32(t + 0x10u)) ^ key) == 0 ? table : 0;
    uint32_t link = g.ld32(t + 4u);
    if (item == 0)
    {
        while (link != 0)
        {
            setReg(ctx, 4, g.ld32(link));
            setReg64(ctx, 5, key);
            setReg(ctx, 6, 0);
            call(rdram, ctx, runtime, 0x1F4EE0u);
            item = reg64(ctx, 2);
            link = g.ld32(link + 4u);
            if (item != 0)
                break;
        }
    }
    setReg64(ctx, 4, table);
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
