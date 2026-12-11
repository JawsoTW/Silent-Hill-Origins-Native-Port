// 0x2FDF98 FormPredictions (dec, bx, by, mbType, motionType, PMV, fieldSelect, dmvector): MPEG-2 form_predictions. Clears the current
// slot's predicted flag (+0x6CC of slot [+0x820], 0x140 bytes each), then forms the forward prediction (mbType & 8, or a P
// picture [+0x160] == 2 with a zero vector) and the backward one (mbType & 4) through 0x2FE8F0 (dec, reference, source field,
// destination field, y offset, height, bx, by; on the stack dx, dy, field (0 / 1), average): frame pictures ([+0x184] == 3,
// references +0x1C8 / +0x1CC) by frame, field or dual-prime motion; field pictures by field, 16x8 or dual-prime motion
// (references +0x1D8 / +0x1E8 forward, +0x1DC / +0x1EC backward; the opposite parity of the second field of a P picture). Dual
// prime gets its extra vectors from 0x2FDE10; an unknown motion type is reported through 0x2FDDC8. PMV is int[2][2][2],
// fieldSelect int[2][2]. Returns 3 when there is no backward prediction (else what the last callee left in v0)
#include "decomp_d.h"

PS2X_DECOMP(0x2FDF98, FormPredictions, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xF0);
    const uint32_t sp = frame.at(0);
    const uint32_t dec = arg(ctx, 0), bx = arg(ctx, 1), by = arg(ctx, 2), mbType = arg(ctx, 3);
    const uint32_t motionType = arg(ctx, 4), pmv = arg(ctx, 5), fieldSelect = arg(ctx, 6), dmvector = arg(ctx, 7);
    const uint32_t dualVectors = sp + 0x20; // what 0x2FDE10 works out: two (dx, dy)
    const uint32_t refs = sp + 0x30;        // field pictures' references: [parity + 2 * opposite]
    const uint32_t kFrame = 3, kP = 2;
    const auto PMV = [&](uint32_t r, uint32_t s, uint32_t t) { return g.ld32(pmv + (r * 4 + s * 2 + t) * 4); };
    const auto select = [&](uint32_t r, uint32_t s) { return g.ld32(fieldSelect + (r * 2 + s) * 4); };
    const auto half = [](uint32_t v) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> 1); };
    // form_prediction: the stack carries dx, dy, the field flag and average
    const auto predict = [&](uint32_t src, uint32_t srcField, uint32_t dstField, uint32_t yOffset, uint32_t height, uint32_t dx,
                             uint32_t dy, uint32_t fieldFlag, uint32_t average) {
        g.st32(sp + 0, dx);
        g.st32(sp + 8, dy);
        g.st32(sp + 0x10, fieldFlag);
        g.st32(sp + 0x18, average);
        jal(rdram, ctx, runtime, 0x2FE8F0u, {dec, src, srcField, dstField, yOffset, height, bx, by});
    };

    g.st32(sp + 0x40, mbType);
    g.st32(dec + g.ld32(dec + 0x820) * 0x140 + 0x6CC, 0);
    uint32_t average = 0; // set once the forward prediction is in
    if ((mbType & 8) != 0 || g.ld32(dec + 0x160) == kP)
    {
        if (g.ld32(dec + 0x184) == kFrame)
        {
            const uint32_t ref = dec + 0x1C8;
            if (motionType == 2 || (mbType & 8) == 0) // frame motion (or a P picture's zero vector)
                predict(g.ld32(ref), 0, 0, 0, 16, PMV(0, 0, 0), PMV(0, 0, 1), 0, 0);
            else if (motionType == 1) // field motion: top and bottom fields
            {
                predict(g.ld32(ref), select(0, 0), 0, 0, 8, PMV(0, 0, 0), half(PMV(0, 0, 1)), 1, 0);
                predict(g.ld32(ref), select(1, 0), 1, 0, 8, PMV(1, 0, 0), half(PMV(1, 0, 1)), 1, 0);
            }
            else if (motionType == 3) // dual prime
            {
                jal(rdram, ctx, runtime, 0x2FDE10u, {dec, dualVectors, dmvector, PMV(0, 0, 0), half(PMV(0, 0, 1))});
                predict(g.ld32(ref), 0, 0, 0, 8, PMV(0, 0, 0), half(PMV(0, 0, 1)), 1, 0);
                predict(g.ld32(ref), 1, 0, 0, 8, g.ld32(dualVectors), g.ld32(dualVectors + 4), 1, 1);
                predict(g.ld32(ref), 1, 1, 0, 8, PMV(0, 0, 0), half(PMV(0, 0, 1)), 1, 0);
                predict(g.ld32(ref), 0, 1, 0, 8, g.ld32(dualVectors + 8), g.ld32(dualVectors + 0xC), 1, 1);
            }
            else
                jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B07B0u, motionType}); // invalid motion type
        }
        else // a field picture
        {
            const uint32_t bottom = g.ld32(dec + 0x184) == 2;
            g.st32(refs + 0, g.ld32(dec + 0x1D8));
            g.st32(refs + 4, g.ld32(dec + 0x1E8));
            g.st32(refs + 8, g.ld32(dec + 0x1DC));
            g.st32(refs + 0xC, g.ld32(dec + 0x1EC));
            // the second field of a P picture predicts the opposite parity from the first field of this frame
            const auto opposite = [&](uint32_t parity) {
                return g.ld32(dec + 0x160) == kP && g.ld32(dec + 0x130) != 0 && (bottom ^ parity) != 0 ? 1u : 0u;
            };
            const auto ref = [&](uint32_t parity, uint32_t other) { return g.ld32(refs + parity * 4 + other * 8); };
            if (motionType == 1 || (mbType & 8) == 0) // field motion
            {
                const uint32_t other = opposite(select(0, 0));
                predict(ref(select(0, 0), other), 0, 0, 0, 16, PMV(0, 0, 0), PMV(0, 0, 1), 0, 0);
            }
            else if (motionType == 2) // 16x8 motion: upper and lower halves
            {
                uint32_t other = opposite(select(0, 0));
                predict(ref(select(0, 0), other), 0, 0, 0, 8, PMV(0, 0, 0), PMV(0, 0, 1), 0, 0);
                other = opposite(select(1, 0));
                predict(ref(select(1, 0), other), 0, 0, 8, 8, PMV(1, 0, 0), PMV(1, 0, 1), 0, 0);
            }
            else if (motionType == 3) // dual prime: the same parity, then the opposite one
            {
                const uint32_t second = g.ld32(dec + 0x130) != 0 ? 1u : 0u;
                jal(rdram, ctx, runtime, 0x2FDE10u, {dec, dualVectors, dmvector, PMV(0, 0, 0), PMV(0, 0, 1)});
                predict(g.ld32(refs + bottom * 4), 0, 0, 0, 16, PMV(0, 0, 0), PMV(0, 0, 1), 0, 0);
                predict(g.ld32(refs + (bottom != 0 ? second * 8 : second * 8 + 4)), 0, 0, 0, 16, g.ld32(dualVectors),
                        g.ld32(dualVectors + 4), 0, 1);
            }
            else
                jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B07D0u, motionType});
        }
        average = 1;
    }
    if ((mbType & 4) == 0)
    {
        ret(ctx, 3); // a delay slot leaves 3 in v0
        return;
    }
    if (g.ld32(dec + 0x184) == kFrame)
    {
        const uint32_t ref = dec + 0x1CC;
        if (motionType == 2)
            predict(g.ld32(ref), 0, 0, 0, 16, PMV(0, 1, 0), PMV(0, 1, 1), 0, average);
        else // field motion (dual prime has no backward vectors)
        {
            predict(g.ld32(ref), select(0, 1), 0, 0, 8, PMV(0, 1, 0), half(PMV(0, 1, 1)), 1, average);
            predict(g.ld32(ref), select(1, 1), 1, 0, 8, PMV(1, 1, 0), half(PMV(1, 1, 1)), 1, average);
        }
    }
    else
    {
        const auto ref = [&](uint32_t parity) { return g.ld32(dec + (parity == 0 ? 0x1DC : 0x1EC)); };
        if (motionType == 1)
            predict(ref(select(0, 1)), 0, 0, 0, 16, PMV(0, 1, 0), PMV(0, 1, 1), 0, average);
        else if (motionType == 2)
        {
            predict(ref(select(0, 1)), 0, 0, 0, 8, PMV(0, 1, 0), PMV(0, 1, 1), 0, average);
            predict(ref(select(1, 1)), 0, 0, 8, 8, PMV(1, 1, 0), PMV(1, 1, 1), 0, average);
        }
        else
            jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B07F0u, motionType});
    }
    retVoid(ctx); // v0: what the last callee left
}
