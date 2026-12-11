// 0x1C3578 HandleCountInput(menu, button): handles up / down on a counter menu. Button 5 raises the count +0x28C when
// the new total is allowed (SumAtLeast250 0x1C38A8 with count + 1), sets the limit (SetLimit_1C3930 with 1) and
// releases the handle [0x6B4398], or releases [0x6B43B0] when it isn't. Button 4 lowers the count: at 0 or above it
// sets the limit (with 0) and releases [0x6B4390], below 0 it clamps to 0 and releases [0x6B43B0]. A handle is
// released (NotifyAndRelease 0x1FF460 on {handle, 0}) unless it is [0x701A70] or empty. Other buttons are used as a
// slot (UseSlot_1AE9B0) unless +0x874 is set. Returns what the last call returned, +0x874, 0 for an empty handle,
// and [0x701A70] or 0x6B0000 (the handle address's upper half) for the kept one.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3578, HandleCountInput, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), button = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const uint32_t sp = frame.at(0);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    // releases the handle at handleAt unless it is [0x701A70] (v0 stays) or empty (v0 = 0)
    const auto release = [&](uint32_t handleAt, uint32_t v0) {
        const uint32_t handle = g.ld32(handleAt);
        if (handle == g.ld32(0x701A70u))
            return finish(v0);
        if (g.ld32(handle) == 0)
            return finish(0u);
        g.st32(sp, handle);
        g.st32(sp + 4u, 0u);
        setReg(ctx, 4, sp);
        return finish(callAt(0x1FF460u)); // NotifyAndRelease
    };
    const auto setLimit = [&](uint32_t up) {
        setReg(ctx, 4, menu);
        setReg(ctx, 5, up);
        return callAt(0x1C3930u); // SetLimit_1C3930
    };

    if (button == 5u)
    {
        setReg(ctx, 5, g.ld32(menu + 0x28Cu) + 1u);
        if (callAt(0x1C38A8u) == 0) // SumAtLeast250 (menu, count + 1)
            return release(0x6B43B0u, 0x6B0000u); // v0 holds the handle's page (lui) when it stays
        g.st32(menu + 0x28Cu, g.ld32(menu + 0x28Cu) + 1u);
        setLimit(1u);
        return release(0x6B4398u, g.ld32(0x701A70u));
    }
    if (button != 4u)
    {
        const uint32_t busy = g.ld32(menu + 0x874u);
        if (busy != 0)
            return finish(busy);
        setReg(ctx, 4, menu);
        return finish(callAt(0x1AE9B0u)); // UseSlot_1AE9B0 (menu, button)
    }
    const uint32_t count = g.ld32(menu + 0x28Cu) - 1u;
    g.st32(menu + 0x28Cu, count);
    if (static_cast<int32_t>(count) < 0)
    {
        g.st32(menu + 0x28Cu, 0u);
        return release(0x6B43B0u, 0x6B0000u);
    }
    setLimit(0u);
    return release(0x6B4390u, 0x6B0000u);
}
