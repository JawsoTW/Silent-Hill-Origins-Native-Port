// 0x2A53C0 SolveRowsByPicking_2A53C0(values, residuals, atLow, atHigh, doneOut, lows, highs, weights; stack +0
// .. +0x20 five more, +0x28 row, +0x30 lane, +0x38 limit, +0x40 adaptive; f12 floor, f14 / f15 the stiffness): the
// 12-byte array heads are copied to the stack (the third stack one 20 bytes). Up to limit times, while the picked
// row / lane (+0x28 / +0x30, 16 bytes a row) isn't -1: the value there becomes residual's target clamped to [low,
// high] (atLow / atHigh 0 when at that end, else 1 / -1), the change goes to 0x2A4DB8 (VU0, with the heads),
// residual += change * (f14 + f15 * weight), and BestPickSearch (0x2A4648) picks the next one. With adaptive on,
// the picks' scores keep a running average, top and bottom, and every count + 1 picks the average is checked
// against the last one (gp-0x7050): no better stops the run; else the next check comes after SoftFloatToUInt
// (0x1F8088) of count * (top - bottom) / average more picks if (top - bottom) * 100 / average + 1 is under the
// current gap. *doneOut = the picks done. f0 as the game leaves it.
// \nPS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).\nPS2RECOMP-QUIRK: the compares follow IEEE
// rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2A53C0, SolveRowsByPicking_2A53C0, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x200);
    auto at = [&](uint32_t o) { return frame.at(o); };
    const uint32_t gp = reg(ctx, 28);
    auto copy12 = [&](uint32_t to, uint32_t from) {
        g.st64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    // the array heads (+0 the array, 16 bytes a row; residuals +4 the count) and pointers to some of them
    const uint32_t values = at(0x00), residuals = at(0x10), atLow = at(0x20), atHigh = at(0x30);
    copy12(values, arg(ctx, 0));
    copy12(residuals, arg(ctx, 1));
    g.st32(at(0xD0), arg(ctx, 4));
    copy12(atLow, arg(ctx, 2));
    g.stf(at(0xF4), ctx->f[12]);
    copy12(atHigh, arg(ctx, 3));
    g.stf(at(0xF8), ctx->f[14]);
    copy12(at(0x40), arg(ctx, 5));
    g.stf(at(0xFC), ctx->f[15]);
    copy12(at(0x50), arg(ctx, 6));
    copy12(at(0x60), arg(ctx, 7));
    g.st32(at(0xD4), at(0x40));
    g.st32(at(0xD8), at(0x50));
    copy12(at(0x70), g.ld32(at(0x200)));
    g.st32(at(0xDC), at(0x60));
    g.st32(at(0xE0), at(0x70));
    copy12(at(0x80), g.ld32(at(0x208)));
    g.st32(at(0xE4), at(0x80));
    g.st32(at(0xE8), at(0x90));
    const uint32_t third = g.ld32(at(0x210));
    g.st64(at(0x90), g.ldu64(third));
    g.st64(at(0x98), g.ldu64(third + 8));
    g.st32(at(0xA0), g.ld32(third + 0x10));
    g.st32(at(0xEC), at(0xB0));
    copy12(at(0xB0), g.ld32(at(0x218)));
    g.st32(at(0xF0), at(0xC0));
    copy12(at(0xC0), g.ld32(at(0x220)));

    const uint32_t row = at(0x228), lane = at(0x230);
    // the place of the picked row / lane in an array (16 bytes a row, as words)
    auto cell = [&](uint32_t array) { return array + (g.ld32(row) << 4) + (g.ld32(lane) << 2); };
    // a u32 to float as the game converts it (cvt.s.w, halved and doubled for one with the top bit)
    auto toFloat = [](uint32_t u) {
        if (static_cast<int32_t>(u) >= 0)
            return FPU_CVT_S_W(u);
        const float h = FPU_CVT_S_W((u >> 1) | (u & 1));
        return FPU_ADD_S(h, h);
    };
    float current = g.ldf(cell(g.ld32(residuals)));
    float target = g.ldf(cell(g.ld32(values)));
    float low = g.ldf(cell(g.ld32(at(0x40))));
    float high = g.ldf(cell(g.ld32(at(0x50))));
    float weight = g.ldf(cell(g.ld32(at(0x60))));
    const uint32_t count = g.ld32(residuals + 4);
    uint32_t checkEvery = count + 1, sinceCheck = 0;
    const int32_t limit = static_cast<int32_t>(g.ld32(at(0x238)));
    float average = 0.0f, top = 0.0f, bottom = g.ldf(gp - 0x7050);
    const float countF = toFloat(count);
    int32_t done = 0;
    if (limit > 0 && g.ld32(row) != 0xFFFFFFFFu)
    {
        float value = FPU_SUB_S(target, current);
        for (;;)
        {
            if (setCC(ctx, FPU_C_LT_S(value, low)))
                value = low;
            if (setCC(ctx, FPU_C_LT_S(high, value)))
                value = high;
            const bool isLow = setCC(ctx, FPU_C_EQ_S(value, low));
            g.stf(cell(g.ld32(values)), value);
            if (isLow)
                g.st32(cell(g.ld32(atLow)), 0);
            else
                g.stf(cell(g.ld32(atLow)), 1.0f);
            if (setCC(ctx, FPU_C_EQ_S(value, high)))
                g.st32(cell(g.ld32(atHigh)), 0);
            else
                g.stf(cell(g.ld32(atHigh)), -1.0f);
            float change = FPU_SUB_S(value, target);
            ctx->f[12] = change;
            call(rdram, ctx, runtime, 0x2A4DB8u, {residuals, g.ld32(at(0xE0)), g.ld32(at(0xE4)), g.ld32(at(0xE8)),
                                                  g.ld32(at(0xEC)), g.ld32(at(0xF0)), g.ld32(row), g.ld32(lane)});
            const float stiffness = FPU_ADD_S(g.ldf(at(0xF8)), FPU_MUL_S(g.ldf(at(0xFC)), weight));
            const uint32_t residualAt = cell(g.ld32(residuals));
            ctx->f[12] = g.ldf(at(0xF4));
            change = FPU_MUL_S(change, stiffness);
            g.stf(residualAt, FPU_ADD_S(g.ldf(residualAt), change));
            call(rdram, ctx, runtime, 0x2A4648u, {row, lane, atLow, atHigh, residuals});
            const float score = ctx->f[0];
            current = g.ldf(cell(g.ld32(residuals)));
            target = g.ldf(cell(g.ld32(values)));
            low = g.ldf(cell(g.ld32(g.ld32(at(0xD4)))));
            high = g.ldf(cell(g.ld32(g.ld32(at(0xD8)))));
            weight = g.ldf(cell(g.ld32(g.ld32(at(0xDC)))));
            if (g.ld32(at(0x240)) != 0)
            {
                // adaptive: every checkEvery picks, is the average better than at the last check?
                ++sinceCheck;
                if (checkEvery < sinceCheck)
                    sinceCheck = 0;
                if (sinceCheck == 0)
                {
                    if (setCC(ctx, FPU_C_LE_S(g.ldf(gp - 0x7050), average)))
                        g.st32(row, 0xFFFFFFFFu); // no better: stop
                    else
                    {
                        const float spread = FPU_SUB_S(top, bottom);
                        g.stf(gp - 0x7050, average);
                        average = FPU_MUL_S(FPU_ADD_S(average, average), 0.5f);
                        const float gap = FPU_ADD_S(FPU_DIV_S(FPU_MUL_S(spread, 100.0f), average), 1.0f);
                        top = score;
                        if (setCC(ctx, FPU_C_LT_S(gap, toFloat(checkEvery))))
                        {
                            ctx->f[12] = FPU_DIV_S(FPU_MUL_S(countF, spread), average);
                            checkEvery = call(rdram, ctx, runtime, 0x1F8088u, {}) + 1;
                        }
                        bottom = score;
                    }
                }
                const float step = FPU_SUB_S(score, average);
                const bool higher = setCC(ctx, FPU_C_LT_S(top, score));
                ctx->f[0] = FPU_MUL_S(step, 0.5f);
                average = FPU_ADD_S(average, ctx->f[0]);
                if (higher)
                    top = score;
                if (setCC(ctx, FPU_C_LT_S(score, bottom)))
                    bottom = score;
            }
            ++done;
            if (!(done < limit) || g.ld32(row) == 0xFFFFFFFFu)
                break;
            value = FPU_SUB_S(target, current);
        }
    }
    g.st32(g.ld32(at(0xD0)), static_cast<uint32_t>(done));
    retVoid(ctx);
}
