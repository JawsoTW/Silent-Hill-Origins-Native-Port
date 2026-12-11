// 0x259A38 GrowTriangleStrip(strip, tri, user, mode): grows a triangle strip (strip: u16 indices +0, count +4) from
// tri across unused neighbours. Neighbours are tri+4 / +8 / +0xC (the first two are the candidates); "unused" is
// the word +0x1C when mode < 4, else +0x18. Each step takes the first unused candidate next of the current triangle,
// marks it (0x2598A0(next, user, mode); the steps are counted at sp+8 and returned), finds its vertex across from
// the shared edge (edges +4.. as {u16 a, u16 b, owner +4}: the side after the one facing the previous triangle) and
// asks 0x2597F8(next, last index, vertex) for the following triangle. When that one is missing or has no unused
// candidate, another neighbour of next (not the previous one, not that one) is tried; if it is usable and the count
// is even, the index two back is repeated (a swap) and the strip goes on from it, else the strip ends. The vertex is
// appended each step. Registers are mirrored as the original leaves them.
// 0xB0-byte frame: user +0, mode +4, steps +8, ra +0x10, fp +0x20, s7..s0 +0x30..+0xA0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x259A38, GrowTriangleStrip, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto lw = [&](uint64_t a) { return sx(g.ld32(static_cast<uint32_t>(a))); };
    const uint64_t strip64 = reg64(ctx, 4);
    const uint32_t strip = static_cast<uint32_t>(strip64);
    Frame f(ctx, 0xB0);
    const uint32_t sp = f.at(0);
    uint64_t s[18]; // s0-s7, then fp
    std::memcpy(s, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(s + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xA0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xA8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x20u), s[16]);
    g.st64(f.at(0x28u), s[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x10u), ra);
    g.st32(sp, reg(ctx, 6));
    g.st32(sp + 4u, reg(ctx, 8));
    g.st32(sp + 8u, 0);
    // the registers the original works in
    uint64_t v0 = reg64(ctx, 2), v1 = reg64(ctx, 3), a0 = reg64(ctx, 4), a1 = reg64(ctx, 5), a2 = reg64(ctx, 6);
    const auto load = [&]() {
        v0 = reg64(ctx, 2), v1 = reg64(ctx, 3), a0 = reg64(ctx, 4), a1 = reg64(ctx, 5), a2 = reg64(ctx, 6);
    };
    uint64_t cur = reg64(ctx, 5); // s0
    uint64_t alt = 0;             // s5
    bool lowMode = false;         // s7
    const auto usedFlag = [&]() { return lowMode ? 0x1Cu : 0x18u; };
    // 1 when t is missing or neither candidate of it is unused (a0 / v1 / v0 as the original computes them)
    const auto deadEnd = [&](uint64_t t) -> uint64_t {
        if (t == 0)
            return 1;
        a0 = 0;
        v0 = lw(t + 4u);
        if (v0 != 0)
        {
            v0 = lw(v0 + usedFlag());
            a0 = v0 != 0 ? 0u : 1u;
        }
        v1 = 0;
        v0 = lw(t + 8u);
        if (v0 != 0)
        {
            v0 = lw(v0 + usedFlag());
            v1 = v0 != 0 ? 0u : 1u;
        }
        v0 = sx(static_cast<uint32_t>(a0 + v1));
        return v0 == 0 ? 1u : 0u;
    };
    if (cur != 0)
    {
        do
        {
            v0 = lw(sp + 4u);
            lowMode = static_cast<int64_t>(v0) < 4;
            // the next triangle: the first unused candidate
            uint64_t next = 0, prevSide = ~0ull; // s2, s3
            v1 = lw(cur + 4u);
            if (v1 != 0)
            {
                v0 = lw(v1 + usedFlag());
                if (v0 == 0)
                    next = v1;
            }
            if (next == 0 && (v1 == 0 || v0 != 0))
            {
                v1 = lw(cur + 8u);
                if (v1 != 0)
                {
                    v0 = lw(v1 + usedFlag());
                    next = v0 != 0 ? 0u : v1;
                }
            }
            v0 = lw(sp + 8u);
            if (next == 0)
                break;
            g.st32(sp + 8u, static_cast<uint32_t>(v0) + 1u);
            setReg64(ctx, 4, next);
            setReg64(ctx, 5, lw(sp));
            setReg64(ctx, 6, lw(sp + 4u));
            setReg64(ctx, 2, sx(static_cast<uint32_t>(v0) + 1u));
            call(rdram, ctx, runtime, 0x2598A0u);
            load();
            // which side of next faces cur
            v0 = lw(next + 4u);
            if (cur == v0)
                prevSide = 0;
            else
            {
                v0 = lw(next + 8u);
                if (cur == v0)
                    prevSide = 1;
                else
                {
                    v0 = lw(next + 0xCu);
                    v1 = 2;
                    v0 = cur ^ v0;
                    if (v0 == 0)
                        prevSide = 2;
                }
            }
            const int32_t side = static_cast<int32_t>(static_cast<uint32_t>(prevSide) + 1u) % 3;
            a2 = lw(next + 4u + static_cast<uint32_t>(side) * 4u);
            v1 = lw(a2 + 4u);
            const uint32_t vertex = v1 != next ? g.ld16(static_cast<uint32_t>(a2)) : g.ld16(static_cast<uint32_t>(a2) + 2u);
            v0 = sx(g.ld32(strip + 4u) << 1) ;
            v1 = lw(strip);
            v0 = sx(static_cast<uint32_t>(v0) + static_cast<uint32_t>(v1));
            const uint64_t prev = cur; // s3
            setReg64(ctx, 4, next);
            setReg(ctx, 5, g.ld16(static_cast<uint32_t>(v0) - 2u));
            setReg(ctx, 6, vertex);
            setReg64(ctx, 2, v0);
            setReg64(ctx, 3, v1);
            call(rdram, ctx, runtime, 0x2597F8u);
            load();
            cur = v0;
            a1 = deadEnd(cur);
            if (a1 == 0)
                v0 = lw(strip + 4u);
            else
            {
                // try another neighbour of next
                v0 = lw(next + 4u);
                bool picked = false;
                if (v0 != prev)
                {
                    if (v0 != cur)
                    {
                        alt = v0;
                        picked = true;
                    }
                    else
                        v0 = lw(next + 8u);
                }
                else
                    v0 = lw(next + 8u);
                if (!picked)
                {
                    if (v0 == prev || v0 == cur)
                    {
                        a0 = lw(next + 0xCu);
                        v0 = a0 ^ cur;
                        if (a0 != prev && v0 != 0)
                            alt = a0;
                    }
                    else
                        alt = v0;
                }
                a1 = deadEnd(alt) ? 0u : 1u;
                if (alt == 0)
                    a1 = 0;
                if (a1 == 0)
                {
                    v0 = lw(strip + 4u);
                    cur = 0;
                }
                else
                {
                    // an odd count ends the strip; an even one repeats the index two back (a swap) and goes on from alt
                    v1 = lw(strip + 4u);
                    v0 = v1 & 1u;
                    cur = 0;
                    if (v0 != 0)
                    {
                        v0 = lw(strip);
                        v1 = sx(static_cast<uint32_t>(v1) << 1);
                    }
                    else
                    {
                        a0 = lw(strip);
                        v1 = sx(static_cast<uint32_t>(v1) << 1);
                        cur = alt;
                        v1 = sx(static_cast<uint32_t>(v1) + static_cast<uint32_t>(a0));
                        v0 = g.ld16(static_cast<uint32_t>(v1) - 4u);
                        g.st16(static_cast<uint32_t>(v1), static_cast<uint16_t>(v0));
                        a0 = sx(g.ld32(strip + 4u) + 1u);
                        v0 = lw(strip);
                        v1 = sx(static_cast<uint32_t>(a0) << 1);
                        g.st32(strip + 4u, static_cast<uint32_t>(a0));
                    }
                    v1 = sx(static_cast<uint32_t>(v1) + static_cast<uint32_t>(v0));
                    g.st16(static_cast<uint32_t>(v1), static_cast<uint16_t>(vertex));
                    v0 = sx(g.ld32(strip + 4u) + 1u);
                    g.st32(strip + 4u, static_cast<uint32_t>(v0));
                    continue;
                }
            }
            // append the vertex
            v1 = lw(strip);
            v0 = sx((static_cast<uint32_t>(v0) << 1) + static_cast<uint32_t>(v1));
            g.st16(static_cast<uint32_t>(v0), static_cast<uint16_t>(vertex));
            v1 = sx(g.ld32(strip + 4u) + 1u);
            g.st32(strip + 4u, static_cast<uint32_t>(v1));
        } while (cur != 0);
    }
    v0 = lw(sp + 8u);
    setReg64(ctx, 3, v1);
    setReg64(ctx, 4, a0);
    setReg64(ctx, 5, a1);
    setReg64(ctx, 6, a2);
    std::memcpy(&ctx->r[16], s, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], s + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
