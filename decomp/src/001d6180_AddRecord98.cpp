// 0x1D6180 AddRecord98(obj, id, name, a, b, c): if obj+0x88 (count) < 64: record = obj+0x84 + count * 0x98 gets
// {id, name (strcpy at +4), +0x84 a, +0x88 b, +0x8C c, +0x94 0}, count += 1, returns the old count; else -1.
// (0x60-byte frame: return address +0, s4..s0 at +0x10..+0x50.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D6180, AddRecord98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a1 = reg64(ctx, 5), a2 = reg64(ctx, 6);
    const uint32_t o = arg(ctx, 0);
    const uint32_t a = arg(ctx, 3), b = static_cast<uint32_t>(reg64(ctx, 8)), c = static_cast<uint32_t>(reg64(ctx, 9));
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
    const uint32_t n = g.ld32(o + 0x88u);
    if (!(static_cast<int32_t>(n) < 0x40))
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t rec = g.ld32(o + 0x84u) + n * 0x98u;
    g.st32(rec, static_cast<uint32_t>(a1));
    setReg64(ctx, 10, a1);
    setReg64(ctx, 5, a2);
    setReg(ctx, 2, n * 0x98u);
    setReg(ctx, 3, 0xFFFFFFFFu);
    setReg(ctx, 4, rec + 4u);
    call(rdram, ctx, runtime, 0x3129C8u);
    g.st32(rec + 0x84u, a);
    g.st32(rec + 0x88u, b);
    g.st32(rec + 0x8Cu, c);
    g.st32(rec + 0x94u, 0);
    const uint32_t old = g.ld32(o + 0x88u);
    g.st32(o + 0x88u, old + 1u);
    ret(ctx, old);
}
