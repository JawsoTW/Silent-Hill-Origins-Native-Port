// 0x283D58 BuildSplineTables(): allocates 12 tables of 257 floats (0x3030 bytes, *0x7310D0 with flags 0x40102; the
// table pointers go to gp-0x77A4 ... gp-0x7778) and fills them for t = i / 256 with the cubic B-spline basis and its
// derivatives: k = gp[-0x7FA8] (1/6) times t^3, ((-3t + 3) t + 3) t + 1, (3t - 6) t^2 + 4, ((-t + 3) t - 3) t + 1;
// half of t^2, (-3t + 2) t + 1, (3t - 4) t, (-t + 2) t - 1; then t, -3t + 1, 3t - 2, -t + 1.
// Returns 1, or 0 with error {0x102, 0x24A120(0x80000013, 0x3030)} (0x24A068) when the allocation fails.
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x283D58, BuildSplineTables, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the error record is built at +0
    constexpr uint32_t kTableSize = 0x404u, kTables = 12, kSteps = 257;
    const uint32_t gp = reg(ctx, 28);
    const uint32_t tablesAt = gp - 0x77A4u; // 12 pointers

    setReg(ctx, 4, kTableSize * kTables);
    setReg(ctx, 5, 0x40102u);
    const uint32_t base = call(rdram, ctx, runtime, g.ld32(0x7310D0u));
    g.st32(tablesAt, base);
    if (base == 0)
    {
        const uint32_t record = stackFrame.at(0);
        g.st32(record, 0x102u);
        setReg(ctx, 4, 0x80000013u);
        setReg(ctx, 5, kTableSize * kTables);
        g.st32(record + 4u, call(rdram, ctx, runtime, 0x24A120u));
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x24A068u);
        return ret(ctx, g.ld32(tablesAt) != 0 ? 1u : 0u);
    }
    for (uint32_t k = 1; k < kTables; ++k)
        g.st32(tablesAt + 4u * k, base + kTableSize * k);

    const float step = fbits(0x3B800000u), minusThree = fbits(0xC0400000u), three = fbits(0x40400000u);
    const float one = fbits(0x3F800000u), six = fbits(0x40C00000u), four = fbits(0x40800000u);
    const float half = fbits(0x3F000000u), two = fbits(0x40000000u), minusFour = fbits(0xC0800000u);
    const float sixth = g.ldf(gp - 0x7FA8u);
    float f[11] = {};
    for (uint32_t i = 0; i < kSteps; ++i)
    {
        auto table = [&](uint32_t k) { return base + kTableSize * k + 4u * i; };
        const float t = mul_s(cvtsw(static_cast<int32_t>(i)), step);
        const float minus3t = mul_s(t, minusThree), plus3t = mul_s(t, three), minusT = neg_s(t);
        const float t2 = mul_s(t, t), t3 = mul_s(t2, t);
        // the cubic basis, times 1/6
        const float b1 = add_s(mul_s(add_s(mul_s(add_s(minus3t, three), t), three), t), one);
        const float b2 = add_s(mul_s(mul_s(sub_s(plus3t, six), t), t), four);
        const float b3 = add_s(mul_s(sub_s(mul_s(add_s(minusT, three), t), three), t), one);
        g.stf(table(0), mul_s(t3, sixth));
        g.stf(table(1), mul_s(b1, sixth));
        g.stf(table(2), mul_s(b2, sixth));
        g.stf(table(3), mul_s(b3, sixth));
        // the first derivative, halved
        const float d1 = add_s(mul_s(add_s(minus3t, two), t), one);
        const float d2 = mul_s(add_s(plus3t, minusFour), t);
        const float d3 = sub_s(mul_s(add_s(minusT, two), t), one);
        g.stf(table(4), mul_s(t2, half));
        g.stf(table(5), mul_s(d1, half));
        g.stf(table(6), mul_s(d2, half));
        g.stf(table(7), mul_s(d3, half));
        // the second derivative
        g.stf(table(8), t);
        g.stf(table(9), add_s(minus3t, one));
        g.stf(table(10), sub_s(plus3t, two));
        const float last = add_s(minusT, one);
        g.stf(table(11), last);
        // what the game leaves in f0 - f10 after the last step
        f[0] = d3, f[1] = b3, f[2] = t;
        f[3] = b2, f[4] = d1, f[5] = d2, f[6] = minus3t, f[7] = plus3t, f[8] = minusT, f[9] = t2, f[10] = last;
    }
    for (int r = 0; r <= 10; ++r)
        ctx->f[r] = f[r];
    ctx->f[11] = one, ctx->f[12] = three, ctx->f[13] = half, ctx->f[14] = sixth, ctx->f[15] = two;
    ctx->f[16] = minusFour, ctx->f[17] = four, ctx->f[18] = six, ctx->f[19] = minusThree;
    return ret(ctx, g.ld32(tablesAt) != 0 ? 1u : 0u);
}
