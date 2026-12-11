// 0x1FE2A8 FindFree_1FC700(x): walks the records that 0x1FC700(&it, x, *0x701A68) starts on the stack (next =
// it + it->size, 0x1FC320(&it, 1) after each step) until one is empty (size 0) or has no flag at +4; returns that
// one's data (+8), or 0. (0x30-byte frame: it at +0, return address +0x10, s0 +0x20.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE2A8, FindFree_1FC700, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    Frame f(ctx, 0x30);
    const uint32_t it = f.at(0);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20), q[0]);
        g.st64(f.at(0x28), q[1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 5, a0);
    setReg(ctx, 6, g.ld32(0x701A68u));
    setReg(ctx, 4, it);
    call(rdram, ctx, runtime, 0x1FC700u);
    uint64_t found = 0;
    if (g.ld32(g.ld32(it)) == 0)
    {
        setReg64(ctx, 2, found);
        return retVoid(ctx);
    }
    for (;;)
    {
        const uint32_t v1 = g.ld32(it);
        if (g.ld32(v1 + 4u) == 0)
            found = sext(v1 + 8u);
        const uint32_t size = g.ld32(v1);
        setReg(ctx, 4, it);
        setReg(ctx, 5, 1);
        g.st32(it, v1 + size);
        call(rdram, ctx, runtime, 0x1FC320u);
        if (g.ld32(g.ld32(it)) == 0 || found != 0)
            break;
    }
    setReg64(ctx, 2, found);
    retVoid(ctx);
}
