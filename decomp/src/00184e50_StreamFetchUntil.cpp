// 0x184E50 StreamFetchUntil(q, id, size, minp, time f12, maxp in t0): the stream slot q->+0x1C[id] (0x10
// bytes: id, previous, current, size) gets its two buffers from q->+0x2C on first use (q->+0x30 grows by twice
// size); q->+0x50 = time, +0x54 = 1.0; while the current sample's time (+4) is not past time, takes the next record
// with this id from the queue at q->+8 (q->+0xC bytes; q->+0x38 grows by its size + 4): current goes to previous
// (0x1D7F70), the record's data to current, the record's id becomes 0xFFFF; then updates *minp / *maxp with the
// samples as the game does (its *maxp test stores to *minp unless time < current); q->+0x18 = 1 when the current
// sample is more than 0.5 behind; returns 1
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x184E50, StreamFetchUntil, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0), id = arg(ctx, 1), size = arg(ctx, 2), minp = arg(ctx, 3), maxp = reg(ctx, 8);
    const float time = farg(ctx, 0);
    const uint32_t slot = g.ld32(q + 0x1C) + id * 16;
    auto stamp = [&](uint32_t sample) { return g.ldf(sample + 4); };
    if (g.ld32(slot + 4) == 0)
    {
        g.st32(slot + 0, id);
        g.st32(slot + 4, g.ld32(q + 0x2C) + g.ld32(q + 0x30));
        const uint32_t used = g.ld32(q + 0x30) + size;
        g.st32(q + 0x30, used);
        g.st32(slot + 8, g.ld32(q + 0x2C) + used);
        g.st32(slot + 0xC, size);
        g.st32(q + 0x30, g.ld32(q + 0x30) + size);
    }
    g.stf(q + 0x50, time);
    g.stf(q + 0x54, 1.0f);
    if (setCC(ctx, FPU_C_LE_S(stamp(g.ld32(slot + 8)), time)))
    {
        while (true)
        {
            int32_t left = static_cast<int32_t>(g.ld32(q + 0xC));
            const uint64_t want = static_cast<uint64_t>(sext(g.ld32(slot)));
            uint32_t rec = g.ld32(q + 8), found = 0;
            while (left >= 5)
            {
                const int32_t step = static_cast<int32_t>(g.ld16(rec + 2) + 4u);
                if (left < step)
                    break;
                left -= step;
                if (static_cast<uint64_t>(g.ld16(rec)) == want)
                {
                    g.st32(q + 0x38, g.ld32(q + 0x38) + static_cast<uint32_t>(step));
                    found = rec;
                    break;
                }
                rec += static_cast<uint32_t>(step);
            }
            if (found == 0)
                break;
            call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(slot + 4), g.ld32(slot + 8), g.ld32(slot + 0xC)});
            g.st32(g.ld32(slot + 8), g.ld32(slot + 4));
            call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(slot + 8) + 4, found + 4, g.ld16(found + 2)});
            g.st16(found, 0xFFFF);
            if (!setCC(ctx, FPU_C_LE_S(stamp(g.ld32(slot + 8)), time)))
                break;
        }
    }
    {
        const uint32_t prev = g.ld32(slot + 4);
        const float tp = stamp(prev);
        if (setCC(ctx, FPU_C_LT_S(stamp(g.ld32(minp)), tp)) && setCC(ctx, FPU_C_LT_S(tp, time)))
            g.st32(minp, prev);
    }
    const uint32_t cur = g.ld32(slot + 8);
    const float tc = stamp(cur), tmax = stamp(g.ld32(maxp));
    ctx->f[0] = tmax;
    if (setCC(ctx, FPU_C_LT_S(tc, tmax)))
    {
        if (!setCC(ctx, FPU_C_LT_S(time, tc)))
            g.st32(minp, cur);
        else
            g.st32(maxp, cur);
    }
    const float t = stamp(g.ld32(slot + 8));
    if (setCC(ctx, FPU_C_LT_S(t, time)))
    {
        ctx->f[0] = 0.5f;
        if (setCC(ctx, FPU_C_LT_S(0.5f, FPU_SUB_S(time, t))))
            g.st32(q + 0x18, 1);
    }
    ret(ctx, 1);
}
