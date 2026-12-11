// 0x1B9F48 StepFadeMenu(menu, step): steps a menu that fades in or out. After the children (ForEachChild24_1AEFE0
// with menu, step) and its waves (StepWaves_1B4DA8 on +0x270, f12 the step's +4), a fading menu (+0x274) steps its
// fade (StepClampLerp 0x1B4078: value +0x27C, position +0x284; f12 the step's +4, f13 0.2, f14 +0x280, toward 1
// when fading in (+0x278), else toward 0). It keeps fading while that answers non-zero; once done a fade-in tells
// the owner +0x264 (vtable +0x258: halfword +0xF8, method +0xFC, with 1) and a fade-out ends the action [0x339168]
// (EndAction_1AFB78 with 0, 1). Returns 0 when not fading, 1 while fading, else what the last call returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B9F48, StepFadeMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const int saves[3][2] = {{16, 0x20}, {17, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    callAt(0x1AEFE0u); // ForEachChild24_1AEFE0 (menu, step)
    setReg(ctx, 4, g.ld32(menu + 0x270u));
    ctx->f[12] = g.ldf(step + 4u);
    callAt(0x1B4DA8u); // StepWaves_1B4DA8
    if (g.ld32(menu + 0x274u) == 0)
        return finish(0u);
    const bool fadeIn = g.ld32(menu + 0x278u) != 0;
    setReg(ctx, 4, menu + 0x27Cu);
    setReg(ctx, 5, menu + 0x284u);
    ctx->f[12] = g.ldf(step + 4u);
    ctx->f[13] = std::bit_cast<float>(0x3E4CCCCDu);
    ctx->f[14] = g.ldf(menu + 0x280u);
    ctx->f[15] = fadeIn ? 0.0f : 1.0f;
    ctx->f[16] = fadeIn ? 1.0f : 0.0f;
    const uint32_t fading = callAt(0x1B4078u) != 0 ? 1u : 0u; // StepClampLerp
    g.st32(menu + 0x274u, fading);
    if (fading != 0)
        return finish(1u);
    if (fadeIn)
    {
        const uint32_t owner = g.ld32(menu + 0x264u);
        const uint32_t vtable = g.ld32(owner + 0x258u);
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, owner);
        setReg(ctx, 4, owner + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0xF8u)))));
        return finish(callAt(g.ld32(vtable + 0xFCu)));
    }
    setReg(ctx, 4, g.ld32(0x339168u));
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 1u);
    return finish(callAt(0x1AFB78u)); // EndAction_1AFB78
}
