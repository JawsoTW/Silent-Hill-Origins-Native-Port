// 0x1EB6C0 LoadPathFloats_1EB6C0(path): +0x10 = the larger of 1 and the counts 0x1E3B20(+4, 0x10) and
// 0x1E3B20(+4, 0x11); 0x1EAE50(path); the float arrays {data, count} 0x1E3B98(+4, 0x10, &a) and (+4, 0x11, &b)
// fill +0x38 and +0x3C of each 0x44-byte point at +0x14 (the last value repeats past an array's end); then
// 0x1EAC28(path).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EB6C0, LoadPathFloats_1EB6C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t path = arg(ctx, 0);
    Frame f(ctx, 0x40);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x30u), q[0]); // the prologue's saves, which 0x1E3B98 sees next to the arrays
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    g.st32(path + 0x10u, 1);
    const int32_t n1 = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(path + 4u), 0x10u}));
    int32_t count = static_cast<int32_t>(g.ld32(path + 0x10u));
    if (!(n1 < count))
        count = n1;
    g.st32(path + 0x10u, static_cast<uint32_t>(count));
    setReg(ctx, 6, static_cast<uint32_t>(count));
    const int32_t n2 = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(path + 4u), 0x11u}));
    const int32_t before = static_cast<int32_t>(g.ld32(path + 0x10u));
    count = n2 < before ? before : n2;
    g.st32(path + 0x10u, static_cast<uint32_t>(count));
    setReg(ctx, 5, n2 < before ? 1u : 0u);
    call(rdram, ctx, runtime, 0x1EAE50u, {path});
    const uint32_t a = f.at(0), b = f.at(0x10u);
    call(rdram, ctx, runtime, 0x1E3B98u, {g.ld32(path + 4u), 0x10u, a});
    call(rdram, ctx, runtime, 0x1E3B98u, {g.ld32(path + 4u), 0x11u, b});
    int32_t i = 0;
    if (static_cast<int32_t>(g.ld32(path + 0x10u)) > 0)
    {
        uint32_t last = 0;
        do
        {
            const uint32_t off = static_cast<uint32_t>(i) * 0x44u;
            const uint32_t e1 = off + g.ld32(path + 0x14u);
            const int32_t c1 = static_cast<int32_t>(g.ld32(a + 4u));
            ctx->f[0] = g.ldf(g.ld32(a) + (static_cast<uint32_t>(i < c1 ? i : c1 - 1) << 2));
            g.stf(e1 + 0x38u, ctx->f[0]);
            const uint32_t e2 = off + g.ld32(path + 0x14u);
            const int32_t c2 = static_cast<int32_t>(g.ld32(b + 4u));
            ctx->f[0] = g.ldf(g.ld32(b) + (static_cast<uint32_t>(i < c2 ? i : c2 - 1) << 2));
            g.stf(e2 + 0x3Cu, ctx->f[0]);
            last = e2;
            setReg(ctx, 6, e1);
            ++i;
        } while (i < static_cast<int32_t>(g.ld32(path + 0x10u)));
        setReg(ctx, 5, last);
        setReg(ctx, 7, static_cast<uint32_t>(i) * 0x44u);
        setReg(ctx, 8, static_cast<uint32_t>(i) * 0x44u);
    }
    call(rdram, ctx, runtime, 0x1EAC28u, {path});
    retVoid(ctx);
}
