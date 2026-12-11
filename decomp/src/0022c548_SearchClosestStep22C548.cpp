// 0x22C548 SearchClosestStep22C548(context, record, index, out, limits): a binary search over record word index
// (low bound) .. word index + 4 (high bound) on a local copy of the 32-byte record. Each step puts the middle value
// in the copy, builds a candidate from it (0x22C4E0(sp+0x20, context, copy)) and measures it (0x22BB08(sp+0x40,
// limits, candidate)); a zero first float of either result moves the low / high bound, otherwise a distance sum
// (+0x14 of both) below the best so far (starting at limits+0x14) is kept in out[index], and the bound moves toward
// the smaller of the two. Returns the best distance in f0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x22C548, SearchClosestStep22C548, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t context = arg(ctx, 0), record = arg(ctx, 1), index = arg(ctx, 2), out = arg(ctx, 3),
                   limits = arg(ctx, 4);
    Frame frame(ctx, 0x100);
    const int saved[] = {21, 23, 16, 17, 18, 19, 20, 22};
    const uint32_t at[] = {0x90, 0x70, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x80};
    for (int i = 0; i < 8; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));
    g.stf(frame.at(0xF8), ctx->f[21]);
    g.stf(frame.at(0xF0), ctx->f[20]);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];
    float best = g.ldf(limits + 0x14u);
    const uint32_t slot = 4u * index;
    int32_t low = static_cast<int32_t>(g.ld32(record + slot)), high = static_cast<int32_t>(g.ld32(record + slot + 0x10u));
    const uint32_t copy = frame.at(0), candidate = frame.at(0x20), measure = frame.at(0x40);
    uint64_t words[4];
    for (uint32_t i = 0; i < 4; ++i)
        words[i] = g.ldu64(record + 8u * i);
    for (uint32_t i = 0; i < 4; ++i)
        g.st64(copy + 8u * i, words[i]);
    setReg64(ctx, 8, words[2]); // t0 / t1 still hold the last two copied doublewords
    setReg64(ctx, 9, words[3]);
    if (high - low < 2)
    {
        ctx->f[0] = best;
        return ret(ctx, 1);
    }
    ctx->f[20] = best;
    while (high - low >= 2)
    {
        const int32_t mid = low + ((high - low) >> 1);
        g.st32(copy + 0x10u + slot, static_cast<uint32_t>(mid));
        call(rdram, ctx, runtime, 0x22C4E0u, {candidate, context, copy});
        call(rdram, ctx, runtime, 0x22BB08u, {measure, limits, candidate});
        ctx->f[21] = 0.0f;
        if (eq_s(g.ldf(candidate), 0.0f))
        {
            low = mid;
            continue;
        }
        if (eq_s(g.ldf(measure), 0.0f))
        {
            high = mid;
            continue;
        }
        const float sum = add_s(g.ldf(candidate + 0x14u), g.ldf(measure + 0x14u));
        if (lt_s(sum, best))
        {
            g.st32(out + slot, g.ld32(copy + 0x10u + slot));
            best = sum;
            ctx->f[20] = best;
        }
        if (lt_s(g.ldf(candidate + 0x14u), g.ldf(measure + 0x14u)))
            low = mid;
        else
            high = mid;
    }
    ctx->f[0] = best;
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    return ret(ctx, static_cast<uint32_t>((high - low) >> 1)); // the loop test's delay slot already halved it
}
