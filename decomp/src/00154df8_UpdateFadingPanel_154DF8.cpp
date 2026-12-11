// 0x154DF8 UpdateFadingPanel(panel, dt f12): advances the panel's timer (+0xAC); once it reaches +0xB0 the fade
// out starts (+0xDC = 1, alpha byte +0xE7 = 0xFF, +0xE0 / +0xF0 = 0, target alpha +0xEB = 0). The three moving
// parts (+0xB4 / +0xB8 / +0xBC) step toward their goals (StepClampLerp 0x1B4078: value +0xC0.., speed +0xD0..,
// 0.75, +0xCC, the limit [0x6BF048] - 5, [0x6BF03C] - 5 and [0x6BF040] + 5) and stay active while it says so. A
// fading panel fades its colour (FadeColor_1B4198 (+0xF0, colour +0xE4, target +0xE8, +0xEC; 0.2, +0xF4)); when the
// fade is over and nothing holds it (+0xE0), +0xA8 is cleared and its two references (0x6F8880, 0x6F8918) released.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x154DF8, UpdateFadingPanel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const uint32_t sp = frame.at(0);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    g.stf(frame.at(0x50), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[31], 8);
    const auto finish = [&](uint64_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x40)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x30)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x20)), 8);
        ctx->f[20] = g.ldf(frame.at(0x50));
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };

    // PS2RECOMP-QUIRK: add.s / sub.s / c.le.s with host float rules
    const float timer = add_s(g.ldf(panel + 0xACu), dt);
    ctx->f[0] = timer;
    g.stf(panel + 0xACu, timer);
    if (le_s(g.ldf(panel + 0xB0u), timer) && g.ld32(panel + 0xDCu) == 0) // time's up: start fading out
    {
        g.st32(panel + 0xDCu, 1u);
        g.st8(panel + 0xE7u, 0xFFu);
        g.st32(panel + 0xE0u, 0u);
        g.st32(panel + 0xF0u, 0u);
        g.st8(panel + 0xEBu, 0u);
    }
    const struct { uint32_t active, limit; bool above; } parts[3] = {
        {0xB4u, 0x6BF048u, false}, {0xB8u, 0x6BF03Cu, false}, {0xBCu, 0x6BF040u, true}};
    for (uint32_t k = 0; k < 3; ++k)
    {
        if (g.ld32(panel + parts[k].active) == 0)
            continue;
        ctx->f[16] = g.ldf(parts[k].limit);
        ctx->f[12] = dt;
        ctx->f[13] = 0.75f;
        setReg(ctx, 4, panel + 0xC0u + k * 4u);
        ctx->f[15] = parts[k].above ? add_s(ctx->f[16], 5.0f) : sub_s(ctx->f[16], 5.0f);
        ctx->f[14] = g.ldf(panel + 0xCCu);
        setReg(ctx, 5, panel + 0xD0u + k * 4u);
        call(rdram, ctx, runtime, 0x1B4078u, {}); // StepClampLerp
        g.st32(panel + parts[k].active, reg64(ctx, 2) != 0 ? 1u : 0u);
    }
    ctx->f[12] = dt;
    if (g.ld32(panel + 0xDCu) == 0)
        return finish(0u);
    for (uint32_t k = 0; k < 4; ++k)
    {
        g.st8(sp + k, g.ld8(panel + 0xE4u + k));
        g.st8(sp + 0x10u + k, g.ld8(panel + 0xE8u + k));
    }
    ctx->f[13] = fbits(0x3E4CCCCDu); // 0.2
    setReg(ctx, 4, panel + 0xF0u);
    setReg64(ctx, 5, g.ld32(sp));
    setReg(ctx, 7, panel + 0xECu);
    setReg64(ctx, 6, g.ld32(sp + 0x10u));
    ctx->f[14] = g.ldf(panel + 0xF4u);
    call(rdram, ctx, runtime, 0x1B4198u, {}); // FadeColor_1B4198
    const uint32_t fading = reg64(ctx, 2) != 0 ? 1u : 0u;
    g.st32(panel + 0xDCu, fading);
    if (fading != 0)
        return finish(1u);
    if (const uint32_t held = g.ld32(panel + 0xE0u); held != 0)
        return finish(sext(held));
    g.st32(panel + 0xA8u, 0u);
    setReg(ctx, 4, panel + 0x38u);
    setReg(ctx, 5, 0x6F8880u);
    call(rdram, ctx, runtime, 0x1FEC30u, {}); // ReleaseRef
    setReg(ctx, 4, panel + 0x38u);
    setReg(ctx, 5, 0x6F8918u);
    call(rdram, ctx, runtime, 0x1FEC30u, {});
    finish(reg64(ctx, 2));
}
