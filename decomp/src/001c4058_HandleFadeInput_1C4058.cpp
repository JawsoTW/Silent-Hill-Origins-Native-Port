// 0x1C4058 HandleFadeInput(menu, button): handles the two fade buttons of a menu. Button 6 fades out and button 7 in
// (Fade_1C42D0 with 0 / 1), then the menu's value is stepped (Lerp_1C43E8, f12 +0x2D0) and its sound played
// (PlayByKind2E8 0x1C43A0). A refused fade releases the handle [0x6B43B0], an accepted one [0x6B43D0] when +0x2E8 is
// set, else [0x6B43D8] (NotifyAndRelease 0x1FF460 on {handle, 0}, unless the handle is [0x701A70] or empty). Other
// buttons are used as a slot (UseSlot_1AE9B0). Returns what the last call returned, 0 for an empty handle, or
// 0x6B0000 (the handle address's upper half) for the kept one.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4058, HandleFadeInput, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), button = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t sp = frame.at(0);
    const int saves[3][2] = {{17, 0x20}, {16, 0x30}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    if (button != 6u && button != 7u)
    {
        setReg(ctx, 4, menu);
        return finish(callAt(0x1AE9B0u)); // UseSlot_1AE9B0 (menu, button)
    }
    setReg(ctx, 5, button == 7u ? 1u : 0u);
    const uint32_t accepted = callAt(0x1C42D0u); // Fade_1C42D0
    ctx->f[12] = g.ldf(menu + 0x2D0u);
    setReg(ctx, 4, menu);
    callAt(0x1C43E8u); // Lerp_1C43E8
    setReg(ctx, 4, menu);
    callAt(0x1C43A0u); // PlayByKind2E8
    const uint32_t handleAt = accepted == 0 ? 0x6B43B0u : g.ld32(menu + 0x2E8u) != 0 ? 0x6B43D0u : 0x6B43D8u;
    const uint32_t handle = g.ld32(handleAt);
    if (handle == g.ld32(0x701A70u))
        return finish(0x6B0000u);
    if (g.ld32(handle) == 0)
        return finish(0u);
    g.st32(sp, handle);
    g.st32(sp + 4u, 0u);
    setReg(ctx, 4, sp);
    return finish(callAt(0x1FF460u)); // NotifyAndRelease
}
