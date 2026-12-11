// 0x2E74C0 EncodeAdpcmBlock(samples, out, prev1, prev2, error1, error2): encodes 28 16-bit samples into one 16-byte
// PS2 ADPCM block. The samples are clamped to -0x7800..0x77FF (a copy on the stack). Each of the five predictors
// (coefficient pairs at 0x6853B0, stored negated) gives the residues sample + c1 * prev1 + c2 * prev2 from the
// integers *prev1 / *prev2; the one with the smallest peak wins (ties keep the first; the peak starts at
// gp-0x7D40), and predictor 0 wins at once when its peak is at most 7. *prev1 / *prev2 become the last two samples.
// The shift is the number of leading bits the peak (clamped to 16 bits) can lose, up to 12: the first one where
// (peak + (bit >> 3)) & bit is set, with bit = 0x2000 >> step (0 when (peak + 0x800) & 0x4000). Header: predictor
// << 4 | shift, then 0. Each residue then gets the error feedback of the floats *error1 / *error2 with the
// predictor's pair, is scaled by 2^shift (as 0x1F6B40 makes the float of 1 << shift), rounded to the top four bits
// ((x + 0x800) & ~0xFFF, clamped to 16 bits) and packed low nibble first; *error2 = *error1 and *error1 = the
// quantized value >> shift minus the residue with feedback. Returns 0; f0 = the last error.
// 0x340-byte frame: the peaks +0, the residues +0x20 (0x70 per predictor), the clamped samples +0x250, the
// residues' address +0x290, ra +0x2A0, fp +0x2B0, s7..s0 +0x2C0..+0x330.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2E74C0, EncodeAdpcmBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t samples = reg(ctx, 4), out = reg(ctx, 5), prev1 = reg(ctx, 6), prev2 = reg(ctx, 7);
    const uint32_t error1 = reg(ctx, 8), error2 = reg(ctx, 9); // s6, s7
    Frame f(ctx, 0x340);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0x330, 0x320, 0x310, 0x300, 0x2F0, 0x2E0, 0x2D0, 0x2C0, 0x2B0}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x2A0u, ra);
    const uint32_t peaks = sp, residues = sp + 0x20u, clamped = sp + 0x250u;
    constexpr uint32_t kCoefficients = 0x6853B0u;
    g.st32(sp + 0x290u, residues);
    float bestPeak = g.ldf(reg(ctx, 28) - 0x7D40u); // f5
    for (uint32_t i = 0; i < 28; ++i)
    {
        const int32_t s = static_cast<int16_t>(g.ld16(samples + i * 2u));
        g.st16(clamped + i * 2u, s >= 0x7800 ? 0x77FFu : s < -0x7800 ? 0x8800u : static_cast<uint32_t>(s));
    }

    // the predictors
    uint32_t best = 0; // s5
    uint32_t p = 0;    // t2
    int32_t last = 0, beforeLast = 0; // t0, t1
    for (;;)
    {
        last = static_cast<int32_t>(g.ld32(prev1));
        beforeLast = static_cast<int32_t>(g.ld32(prev2));
        const uint32_t peak = peaks + p * 4u, row = residues + p * 0x70u;
        g.st32(peak, 0);
        const float c1 = g.ldf(kCoefficients + p * 8u), c2 = g.ldf(kCoefficients + p * 8u + 4u);
        for (uint32_t i = 0; i < 28; ++i)
        {
            const int32_t s = static_cast<int16_t>(g.ld16(clamped + i * 2u));
            const float residue = add_s(cvtsw(s), add_s(mul_s(c1, cvtsw(last)), mul_s(c2, cvtsw(beforeLast))));
            g.stf(row + i * 4u, residue);
            const float size = abs_s(residue);
            if (lt_s(g.ldf(peak), size))
                g.stf(peak, size);
            beforeLast = last;
            last = static_cast<int16_t>(g.ld16(clamped + i * 2u));
        }
        if (lt_s(g.ldf(peak), bestPeak))
        {
            bestPeak = g.ldf(peak);
            best = p;
        }
        if (p++ == 0 && le_s(g.ldf(peaks), fbits(0x40E00000u))) // 7
        {
            best = 0;
            break;
        }
        if (p >= 5)
            break;
    }
    g.st32(prev1, static_cast<uint32_t>(last));
    int32_t peak = cvtws(g.ldf(peaks + best * 4u));
    g.st32(prev2, static_cast<uint32_t>(beforeLast));
    peak = peak > 0x7FFF ? 0x7FFF : peak < -0x8000 ? -0x8000 : peak;
    // the shift
    uint32_t shift = 0;          // s3
    int32_t bit = 0x4000;        // s1
    if (((peak + 0x800) & 0x4000) == 0)
    {
        shift = 1;
        for (;;)
        {
            bit >>= 1;
            if (shift >= 12 || ((peak + (bit >> 3)) & bit) != 0)
                break;
            ++shift;
        }
    }
    g.st8(out, (best << 4) | (shift & 0xFu));
    g.st8(out + 1u, 0);
    // 2^shift as a float (the loop's registers as the game leaves them)
    setReg64(ctx, 4, 1ull << (shift & 63u));
    const bool early = p < 5; // (predictor 0 won at once: the loop's pointers were not moved on)
    setReg(ctx, 5, peaks + (early ? 0u : 5u * 4u));
    setReg(ctx, 8, static_cast<uint32_t>(last));
    setReg(ctx, 9, static_cast<uint32_t>(beforeLast));
    setReg(ctx, 10, p);
    setReg(ctx, 11, early ? 0u : 5u * 0x70u);
    call(rdram, ctx, runtime, 0x1F6B40u);
    const float scale = ctx->f[0]; // f4
    const float c1 = g.ldf(kCoefficients + best * 8u), c2 = g.ldf(kCoefficients + best * 8u + 4u);
    uint32_t at = out + 2u; // s2
    const uint32_t row = residues + best * 0x70u;
    for (uint32_t i = 0; i < 28; ++i)
    {
        const float fed = add_s(add_s(g.ldf(row + i * 4u), mul_s(c1, g.ldf(error1))), mul_s(c2, g.ldf(error2)));
        int32_t q = static_cast<int32_t>(static_cast<uint32_t>(cvtws(mul_s(fed, scale)) + 0x800) & 0xFFFFF000u);
        q = q > 0x7FFF ? 0x7FFF : q < -0x8000 ? -0x8000 : q;
        if ((i & 1u) != 0)
        {
            g.st8(at, g.ld8(at) | (static_cast<uint32_t>(q >> 8) & 0xFFFFFFF0u));
            ++at;
        }
        else
            g.st8(at, static_cast<uint32_t>(q >> 12) & 0xFu);
        const float before = g.ldf(error1);
        const float quantized = cvtsw(q >> (shift & 31u));
        g.stf(error2, before);
        ctx->f[0] = sub_s(quantized, fed);
        g.stf(error1, ctx->f[0]);
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
