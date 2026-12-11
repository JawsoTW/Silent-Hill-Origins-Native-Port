// 0x159238 BuildPoints_159238(shape): builds the shape's point list from its geometry (+0x274). It copies the
// vertex and triangle counts (+0x280 / +0x284), empties the eight height bands (+0x2DC, 16 bytes each, count at +0xC),
// locks the geometry and allocates a 0x38-byte point per vertex (+0x35C; +0x360 ends on the highest one). Each point
// keeps its vertex at +0 and +0x18. Points below a quarter of the way up are "base" points (+0x30 = 1, counted at
// +0x28C, widest x/z reach kept); the rest (+0x288) go into one of the eight bands by height (+0x34 = band). Each
// triangle adds its three edges as pairs (AddPair_15A578), the geometry is unlocked, the average pair length and its
// square go to +0x2A8 / +0x2AC, and the pairs are sorted (SortPairsByDepth). Returns what the sort leaves.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x159238, BuildPoints_159238, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t shape = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t shorts = frame.at(0), edge = frame.at(0x10);
    const uint32_t bands = shape + 0x2DC;
    const auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };

    uint32_t geometry = g.ld32(shape + 0x274);
    g.st32(shape + 0x280, g.ld32(geometry + 0x14));
    g.st32(shape + 0x284, g.ld32(geometry + 0x10));
    const uint32_t triangles = g.ld32(geometry + 0x2C);
    g.st32(shape + 0x278, g.ld32(g.ld32(geometry + 0x5C) + 0x14));
    for (uint32_t k = 0; k < 8 * 4; ++k)
        g.st32(bands + 4 * k, 0);
    setReg64(ctx, 6, ~0ull); // a2 = -1 after the clearing loop, seen by the lock
    call(rdram, ctx, runtime, 0x256620u, {g.ld32(shape + 0x274), 6}); // RpGeometryLock
    {
        const int64_t product = int64_t(int32_t(g.ld32(shape + 0x280))) * 0x38;
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        const uint32_t points = call(rdram, ctx, runtime, 0x202490u, {uint32_t(product), 2});
        g.st32(shape + 0x35C, points);
        g.st32(shape + 0x360, points);
    }

    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / div.s / sqrt.s / cvt.w.s / cvt.s.w / c.lt.s go through the
    // recompiler's FPU helpers.
    uint32_t vertex = g.ld32(shape + 0x278);
    float lowest = g.ldf(vertex + 4), highest = lowest;
    uint32_t point = g.ld32(shape + 0x360);
    for (int32_t k = 0; k < int32_t(g.ld32(shape + 0x280)); ++k, vertex += 0xC, point += 0x38)
    {
        copy3(point + 0x18, vertex);
        copy3(point, vertex);
        g.st32(point + 0x24, 0);
        g.st32(point + 0x28, 0);
        g.st32(point + 0x2C, 0);
        const float y = g.ldf(point + 0x1C);
        if (lt_s(y, lowest))
            lowest = y;
        if (lt_s(highest, y))
        {
            g.st32(shape + 0x360, point);
            highest = y;
        }
    }

    const float base = add_s(mul_s(sub_s(highest, lowest), fbits(0x3E800000u)), lowest); // a quarter of the way up
    g.st32(shape + 0x288, 0);
    g.st32(shape + 0x28C, 0);
    float reach = 0.0f;
    int32_t k = 0;
    point = g.ld32(shape + 0x35C);
    for (; k < int32_t(g.ld32(shape + 0x280)); ++k, point += 0x38)
    {
        const float y = g.ldf(point + 0x1C);
        if (lt_s(y, base))
        {
            g.st32(shape + 0x28C, g.ld32(shape + 0x28C) + 1);
            g.st32(point + 0x30, 1);
            const float x = g.ldf(point + 0x18), z = g.ldf(point + 0x20);
            const float spread = add_s(mul_s(x, x), mul_s(z, z));
            if (lt_s(reach, spread))
                reach = spread;
            continue;
        }
        const float span = sub_s(highest, base);
        g.st32(shape + 0x288, g.ld32(shape + 0x288) + 1);
        g.st32(point + 0x30, 0);
        int32_t band = cvtws(mul_s(div_s(sub_s(g.ldf(point + 0x1C), base), span), fbits(0x41000000u)));
        if (!(band < 8))
            band = 7;
        if (!(-1 < band))
            band = 0;
        const uint32_t at = bands + 0x10 * uint32_t(band);
        g.st32(at + 0xC, g.ld32(at + 0xC) + 1);
        g.st32(point + 0x34, at);
    }
    setReg(ctx, 6, uint32_t(k)); // registers the loop leaves, seen by the unlock when there are no triangles
    if (int32_t(g.ld32(shape + 0x280)) > 0)
    {
        setReg(ctx, 7, shape + 0x2E8);
        setReg(ctx, 8, 0xFFFFFFFFu);
        setReg(ctx, 9, 7);
        setReg(ctx, 10, 1);
    }
    ctx->f[12] = reach;
    float width = sqrt_s(reach);
    if (!eq_s(width, width))
    {
        call(rdram, ctx, runtime, 0x26D4B8u, {}); // sqrtf for the NaN case
        width = ctx->f[0];
    }
    g.stf(shape + 0x290, width);

    uint32_t triangle = triangles;
    for (int32_t t = 0; t < int32_t(g.ld32(shape + 0x284)); ++t, triangle += 8)
    {
        call(rdram, ctx, runtime, 0x256560u, {g.ld32(shape + 0x274), triangle, shorts, shorts + 2, shorts + 4}); // GetShorts3
        const uint32_t a = g.ld16(shorts), b = g.ld16(shorts + 2);
        call(rdram, ctx, runtime, 0x15A578u, {shape, a, b}); // AddPair_15A578
        call(rdram, ctx, runtime, 0x15A578u, {shape, g.ld16(shorts + 2), g.ld16(shorts + 4)});
        call(rdram, ctx, runtime, 0x15A578u, {shape, g.ld16(shorts + 4), g.ld16(shorts)});
    }
    call(rdram, ctx, runtime, 0x256670u, {g.ld32(shape + 0x274)}); // RpGeometryUnlock

    float total = 0.0f;
    for (int32_t p = 0; p < int32_t(g.ld32(shape + 0x298)); ++p)
    {
        const uint32_t pair = g.ld32(shape + 0x364) + 8 * uint32_t(p);
        const uint32_t from = g.ld32(pair), to = g.ld32(pair + 4);
        g.stf(edge, sub_s(g.ldf(from + 0x18), g.ldf(to + 0x18)));
        g.stf(edge + 4, sub_s(g.ldf(from + 0x1C), g.ldf(to + 0x1C)));
        g.stf(edge + 8, sub_s(g.ldf(from + 0x20), g.ldf(to + 0x20)));
        call(rdram, ctx, runtime, 0x24EAA0u, {edge}); // Vec3Length
        total = add_s(total, ctx->f[0]);
    }
    const float average = div_s(total, cvtsw(int32_t(g.ld32(shape + 0x298))));
    g.stf(shape + 0x2A8, average);
    g.stf(shape + 0x2AC, mul_s(average, average));
    (static_cast<void>(call(rdram, ctx, runtime, 0x15A6A0u, {shape})), retVoid(ctx)); // SortPairsByDepth
}
