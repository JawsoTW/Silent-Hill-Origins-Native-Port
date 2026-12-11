// 0x15C300 DrawRibbonTrail(trail): draws a ribbon from the newest records of a ring (+0x20: records 0x14 bytes
// {points, alpha, along}, count +8, capacity +0xC, head +0x18; read newest first). Each record gives one column of
// +0x30 (a byte) points (12 bytes each, from its first word). Along the trail u runs from (along - the first's) * k
// (k = 15 for a long trail, +0x48 over 2, else 3 / +0x48) and alpha falls by a step (1/128, or +0x4C / 15 / +0x48)
// from 1, times the record's alpha * 255 (0 for the first, clamped to 255). Columns whose neighbours are both clear
// are left out. v runs down a column by +0x2C. Each column after the first is joined to the one before by two
// triangles per point. The vertices (0x24 bytes: position, colour = alpha in all four bytes, u, v) are built on the
// stack from sp, the indices (16-bit) from sp+0x4800, a 12-byte record table at sp+0x59E0. With any triangles, the
// state hooks at [0x730FD8] (+0x14 get, +0x10 set) set texture +0x40 and blending, the packet goes to the GS
// (SendPacketToGs 0x247FA8 with +0x24's +4 + 0x10, 0x19) and is drawn (Im2DRenderPrimitive 3), and the two saved
// states are put back. Leaves lo / hi, f0 and the registers the hooks see as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x15C300, DrawRibbonTrail, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t trail = arg(ctx, 0);
    const Frame frame(ctx, 0x60B0);
    const uint32_t sp = frame.at(0);
    const int saves[9][2] = {{17, 0x6090}, {18, 0x6080}, {21, 0x6050}, {23, 0x6030}, {16, 0x60A0},
                             {19, 0x6070}, {20, 0x6060}, {22, 0x6040}, {31, 0x6020}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 12; ++k)
            g.st8(to + k, g.ld8(from + k));
    };
    const uint32_t vertices = sp, indexStart = sp + 0x4800u, table = sp + 0x59E0u;
    // a0-t3 as the game leaves them for the first hook call
    uint32_t a0, a1, a2, a3, t0, t1 = static_cast<uint32_t>(reg64(ctx, 9)), t2 = indexStart, t3 = 0;

    // which record is the n-th newest
    const auto recordOf = [&](uint32_t ring, uint32_t n) {
        const uint32_t count = g.ld32(ring + 8u), cap = g.ld32(ring + 0xCu);
        const uint32_t i = lt(n, count) ? n : count - 1u;
        uint32_t at = lt(cap, i + 1u) ? (cap - 1u) - (i - g.ld32(ring + 0x18u)) : (cap - 1u) - i;
        if (!lt(at, g.ld32(ring + 8u)))
            at = 0;
        return g.ld32(ring) + mult(at, 0x14u);
    };

    // PS2RECOMP-QUIRK: mul.s / div.s / sub.s / add.s / cvt.w.s / c.lt.s with host float rules
    uint32_t ring = g.ld32(trail + 0x20u);
    const uint32_t count = g.ld32(ring + 8u); // t7
    const float fadeFrom = mul_s(g.ldf(trail + 0x4Cu), fbits(0x3D888889u));
    float scale = div_s(3.0f, g.ldf(trail + 0x48u));
    float fade = div_s(fadeFrom, g.ldf(trail + 0x48u));
    const uint32_t points = g.ld8(trail + 0x30u); // t4
    a2 = g.ld32(ring + 0xCu);
    a1 = lt(0u, count) ? 0u : count - 1u;
    a3 = recordOf(ring, 0u);
    a1 = 0; // (recomputed below for the residue)
    {
        const uint32_t i = lt(0u, count) ? 0u : count - 1u;
        const uint32_t cap = g.ld32(ring + 0xCu);
        a1 = lt(cap, i + 1u) ? (cap - 1u) - (i - g.ld32(ring + 0x18u)) : (cap - 1u) - i;
        if (!lt(a1, g.ld32(ring + 8u)))
            a1 = 0;
    }
    a0 = g.ld32(g.ld32(a3) + 8u);
    copy12(sp + 0x5FE0u, g.ld32(a3));
    copy12(sp + 0x5FF0u, sp + 0x5FE0u);
    ctx->f[0] = 2.0f;
    float start = 0.0f;
    if (lt_s(2.0f, g.ldf(trail + 0x48u))) // a long trail
    {
        a1 = ring;
        const uint32_t n = g.ld32(ring + 8u);
        a2 = n - 1u;
        const uint32_t last = (lt(0x80u, n) ? 0x80u : n - 1u) + 1u;
        a0 = lt(g.ld32(ring + 0xCu), last) ? 1u : 0u;
        ctx->f[0] = g.ldf(a3 + 8u);
        scale = 15.0f;
        fade = fbits(0x3C000000u);
        start = mul_s(ctx->f[0], 15.0f);
    }

    // the record table: {record, alpha, u}
    uint32_t columns = 0; // t5
    t0 = 0;
    a3 = table + 4u;
    if (lt(0u, count))
    {
        ring = g.ld32(trail + 0x20u);
        a2 = ring;
        t1 = table;
        float alphaScale = 1.0f; // f3
        for (t0 = 0;;)
        {
            const uint32_t record = recordOf(ring, t3);
            a1 = g.ld32(ring + 0xCu);
            g.st32(t1, record);
            g.stf(a3 + 4u, sub_s(mul_s(g.ldf(record + 8u), scale), start));
            const float level = mul_s(mul_s(alphaScale, g.ldf(record + 4u)), 255.0f);
            const int32_t alpha = cvtws(level);
            ctx->f[0] = std::bit_cast<float>(alpha);
            ctx->f[1] = level;
            if (alpha < 0 || t0 == 0)
                a0 = 0;
            else
                a0 = alpha < 0x100 ? static_cast<uint32_t>(alpha) : 0xFFu;
            alphaScale = sub_s(alphaScale, fade);
            g.st32(a3, a0);
            ++t3;
            a3 += 0xCu;
            t1 += 0xCu;
            if (lt_s(alphaScale, 0.0f))
                alphaScale = 0.0f;
            ++columns;
            ++t0;
            if (!lt(t0, count))
                break;
        }
    }

    // the columns and their triangles
    uint32_t vertexCount = 0, indexCount = 0, column = vertices; // s5, s2, t8
    a3 = table;
    if (lt(0u, columns))
    {
        const uint32_t lastColumn = columns - 1u, stride = mult(points, 0x24u);
        uint32_t joinFrom = 0xFFFFFFFFu; // t6
        for (uint32_t i = 0; lt(i, columns); a3 += 0xCu)
        {
            t0 = g.ld32(a3 + 4u);
            ctx->f[1] = 0.0f;
            t3 = 1;
            if (t0 == 0 && lt(0u, i) && g.ld32(a3 - 8u) == 0)
            {
                joinFrom = 0xFFFFFFFFu;
                if (lt(i, lastColumn) && g.ld32(a3 + 0x10u) == 0)
                    t3 = 0;
            }
            const uint32_t next = i + 1u;
            if (joinFrom != 0xFFFFFFFFu)
            {
                t1 = points - 1u;
                a1 = 0;
                if (lt(0u, t1))
                {
                    a2 = joinFrom + points + 1u;
                    a0 = joinFrom + points;
                    uint32_t v1 = joinFrom + 1u;
                    do
                    {
                        g.st16(t2 + 2u, static_cast<uint16_t>(v1));
                        g.st16(t2, static_cast<uint16_t>(joinFrom + a1));
                        ++a1;
                        g.st16(t2 + 4u, static_cast<uint16_t>(a0));
                        indexCount += 6u;
                        g.st16(t2 + 6u, static_cast<uint16_t>(v1));
                        g.st16(t2 + 8u, static_cast<uint16_t>(a2));
                        ++v1;
                        g.st16(t2 + 0xAu, static_cast<uint16_t>(a0));
                        ++a2;
                        t2 += 0xCu;
                        ++a0;
                    } while (lt(a1, t1));
                }
            }
            joinFrom = vertexCount;
            if (t3 == 0)
                joinFrom = 0xFFFFFFFFu;
            else
            {
                a1 = joinFrom + points;
                if (points != 0)
                {
                    a0 = column;
                    a2 = 0;
                    for (t1 = points; t1 != 0; --t1)
                    {
                        const uint32_t from = a2 + g.ld32(g.ld32(a3));
                        for (uint32_t k = 0; k < 12u; k += 4u)
                            g.st32(sp + 0x6000u + k, g.ld32(from + k));
                        copy12(a0, sp + 0x6000u);
                        g.stf(a0 + 0x1Cu, g.ldf(a3 + 8u));
                        g.stf(a0 + 0x20u, ctx->f[1]);
                        for (uint32_t k = 0xC; k < 0x10u; ++k)
                            g.st8(a0 + k, static_cast<uint8_t>(t0));
                        a0 += 0x24u;
                        ctx->f[0] = g.ldf(trail + 0x2Cu);
                        a2 += 0xCu;
                        ctx->f[1] = add_s(ctx->f[1], ctx->f[0]);
                    }
                }
                vertexCount = a1;
                column += stride;
            }
            i = next;
        }
        a3 += 0; // the loop's delay slot left a3 at the entry after the last
    }

    if (!lt(0u, indexCount))
        return finish(0x730000u);
    constexpr uint32_t kStates = 0x730FD8u;
    const auto state = [&](uint32_t hook, uint32_t which, uint32_t value) {
        setReg(ctx, 4, which);
        setReg(ctx, 5, value);
        call(rdram, ctx, runtime, g.ld32(kStates + hook), {});
    };
    setReg(ctx, 6, a2);
    setReg(ctx, 7, a3);
    setReg(ctx, 8, t0);
    setReg(ctx, 9, t1);
    setReg(ctx, 10, t2);
    setReg(ctx, 11, t3);
    state(0x14u, 8u, sp + 0x6010u);
    state(0x14u, 0x14u, sp + 0x6014u);
    state(0x10u, 0xCu, 1u);
    state(0x10u, 1u, g.ld32(trail + 0x40u));
    state(0x10u, 0x14u, 1u);
    state(0x10u, 9u, 2u);
    state(0x10u, 0xAu, 5u);
    state(0x10u, 0xBu, 2u);
    state(0x10u, 8u, 0u);
    setReg(ctx, 4, vertices);
    setReg(ctx, 5, vertexCount);
    setReg(ctx, 6, g.ld32(g.ld32(trail + 0x24u) + 4u) + 0x10u);
    setReg(ctx, 7, 0x19u);
    const uint32_t sent = call(rdram, ctx, runtime, 0x247FA8u, {}); // SendPacketToGs
    setReg(ctx, 6, indexCount);
    if (sent != 0)
    {
        setReg(ctx, 4, 3u);
        setReg(ctx, 5, indexStart);
        call(rdram, ctx, runtime, 0x2480A8u, {}); // Im2DRenderPrimitive2480A8
        call(rdram, ctx, runtime, 0x248058u, {}); // ClearCurrentRecord48
    }
    state(0x10u, 8u, g.ld32(sp + 0x6010u) != 0 ? 1u : 0u);
    state(0x10u, 0x14u, g.ld32(sp + 0x6014u));
    finish(static_cast<uint32_t>(reg64(ctx, 2)));
}
