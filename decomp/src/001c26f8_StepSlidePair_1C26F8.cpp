// 0x1C26F8 StepSlidePair(menu, step): steps a menu's two sliding parts. After the children (ForEachChild24_1AEFE0
// with menu, step) each part that is still moving (+0x2BC / +0x2C0) is stepped toward its target (StepClampLerp
// 0x1B4078: values +0x2C4 / +0x2C8, positions +0x2D0 / +0x2D4; f12 the step's +4, f13 0.33, f14 +0x2CC, f15 the
// part's base +0x2D8 / +0x2DC minus / plus 10, f16 the base), keeps moving while it answers non-zero, and its
// position goes to its sprite (+0x2B4 / +0x2B8, +4). Returns the last part's moving flag (0 when it was still).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1C26F8, StepSlidePair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    callAt(0x1AEFE0u); // ForEachChild24_1AEFE0 (menu, step)
    uint32_t moving = 0;
    // part k: flag +0x2BC / +0x2C0, value +0x2C4 / +0x2C8, position +0x2D0 / +0x2D4, base +0x2D8 / +0x2DC, sprite +0x2B4 / +0x2B8
    for (uint32_t k = 0; k < 2u; ++k)
    {
        moving = g.ld32(menu + 0x2BCu + 4u * k);
        if (moving == 0)
            continue;
        const float base = g.ldf(menu + 0x2D8u + 4u * k);
        ctx->f[0] = 10.0f;
        ctx->f[16] = base;
        ctx->f[12] = g.ldf(step + 4u);
        // PS2RECOMP-QUIRK: sub.s / add.s with host float rules
        ctx->f[15] = k == 0 ? sub_s(base, 10.0f) : add_s(base, 10.0f);
        ctx->f[13] = std::bit_cast<float>(0x3EA8F5C3u);
        ctx->f[14] = g.ldf(menu + 0x2CCu);
        setReg(ctx, 4, menu + 0x2C4u + 4u * k);
        setReg(ctx, 5, menu + 0x2D0u + 4u * k);
        moving = callAt(0x1B4078u) != 0 ? 1u : 0u; // StepClampLerp
        ctx->f[0] = g.ldf(menu + 0x2D0u + 4u * k);
        g.st32(menu + 0x2BCu + 4u * k, moving);
        g.stf(g.ld32(menu + 0x2B4u + 4u * k) + 4u, ctx->f[0]);
    }
    return finish(moving);
}
