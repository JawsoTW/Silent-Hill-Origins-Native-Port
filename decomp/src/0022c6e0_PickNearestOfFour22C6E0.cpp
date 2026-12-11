// 0x22C6E0 PickNearestOfFour22C6E0(a0, limits, src, dst): asks 0x22C548 for four distances (index 0-3, with a byte
// scratch at sp+0x10 and the limits pointer in t0), keeps the first smallest one and, when it is below the float at
// limits+0x14, copies the 32-byte record src to dst (unaligned), then writes the chosen index's scratch byte into
// dst word i and src word 4+i. Returns 1 then, else 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x22C6E0, PickNearestOfFour22C6E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4), limits = reg64(ctx, 5), src = reg64(ctx, 6), dst = reg64(ctx, 7);
    Frame frame(ctx, 0x80);
    // the game's own frame holds what its prologue saved (0x22C548 gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[20], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t scratch = frame.at(0x10);
    float distance[4];
    for (uint32_t i = 0; i < 4; ++i)
    {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, src);
        setReg64(ctx, 6, i);
        setReg64(ctx, 7, scratch);
        setReg64(ctx, 8, limits);
        call(rdram, ctx, runtime, 0x22C548u, {});
        distance[i] = ctx->f[0];
        g.stf(frame.at(4 * i), distance[i]);
    }
    uint32_t best = 0;
    for (uint32_t i = 0; i < 4; ++i)
    {
        ctx->f[1] = g.ldf(frame.at(4 * i));
        ctx->f[0] = g.ldf(frame.at(4 * best));
        if (lt_s(ctx->f[1], ctx->f[0]))
            best = i;
    }
    const uint32_t lim = static_cast<uint32_t>(limits), s = static_cast<uint32_t>(src), d = static_cast<uint32_t>(dst);
    ctx->f[0] = g.ldf(lim + 0x14u);
    ctx->f[1] = g.ldf(frame.at(4 * best));
    if (!lt_s(ctx->f[1], ctx->f[0]))
        return ret(ctx, 0);
    const uint32_t chosen = g.ld8(scratch + 4 * best);
    uint64_t record[4];
    for (uint32_t i = 0; i < 4; ++i)
        record[i] = g.ldu64(s + 8 * i);
    for (uint32_t i = 0; i < 4; ++i)
        g.stu64(d + 8 * i, record[i]);
    g.st32(d + 4 * best, chosen);
    g.st32(s + 4 * best + 0x10u, chosen);
    return ret(ctx, 1);
}
