// 0x1C0160 StepTabMenu(menu, step, amount f12): handles a step on a tab menu. When the step is the current one
// (Global339234 0x1B3898): with +0x2F8 set the part +0x40 is told (method at vtable +0x258 slot +0x50, step, 1.0);
// otherwise a window is opened (OpenWindow_1EFC50([0x6B4120], 0, 0, 1, 0, 2.5)), +0x304 = 0, +0x308 = +0x300 = 1 and
// 64 bytes at block +0x44 +0xF8 are cleared. Then the handle [0x6B4430] (or [0x6B43B8] when +0x274 is clear), unless
// it is the empty one [0x701A70] or has no first word, is released (NotifyAndRelease 0x1FF460 with {handle, 0}).
// For any other step, when +0x274 is set: the slot is used (UseSlot_1AE9B0), and the step is either the toggle one
// (Global339230 0x1B3888, Toggle_1C02C0) or, when 4..7, a direction (PickDirection_1BF368(menu, step)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C0160, StepTabMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint64_t step = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    g.stf(frame.at(0x40u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg64(ctx, 16, step);
    setReg(ctx, 17, menu);
    ctx->f[20] = ctx->f[12];
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
        ctx->f[20] = g.ldf(frame.at(0x40u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };

    const uint64_t current = callAt(0x1B3898u); // Global339234
    if (step == current)
    {
        setReg64(ctx, 5, step);
        if (g.ld32(menu + 0x2F8u) != 0)
        {
            const uint32_t part = g.ld32(menu + 0x40u);
            setReg(ctx, 6, part);
            ctx->f[12] = 1.0f;
            const uint32_t vt = g.ld32(part + 0x258u);
            setReg(ctx, 2, vt);
            setReg(ctx, 3, g.ld32(vt + 0x54u));
            setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
            callAt(g.ld32(vt + 0x54u)); // part's method +0x50 (step, 1.0)
        }
        else
        {
            ctx->f[12] = 2.5f;
            setReg(ctx, 2, 0x6B0000u);
            setReg(ctx, 4, g.ld32(0x6B4120u));
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0u);
            setReg(ctx, 7, 1u);
            setReg(ctx, 8, 0u);
            setReg(ctx, 16, 1u);
            callAt(0x1EFC50u); // OpenWindow_1EFC50
            g.st32(menu + 0x304u, 0u);
            g.st32(menu + 0x308u, 1u);
            setReg(ctx, 4, g.ld32(menu + 0x44u) + 0xF8u);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0x40u);
            callAt(0x3124F4u); // memset(block + 0xF8, 0, 64)
            g.st32(menu + 0x300u, 1u);
        }
        const uint32_t handle = g.ld32(menu + 0x274u) != 0 ? g.ld32(0x6B4430u) : g.ld32(0x6B43B8u);
        setReg(ctx, 2, 0x6B0000u);
        setReg(ctx, 4, 0x700000u);
        setReg(ctx, 5, handle);
        setReg(ctx, 3, g.ld32(0x701A70u));
        if (handle == g.ld32(0x701A70u))
            return finish();
        setReg(ctx, 2, g.ld32(handle));
        setReg(ctx, 4, frame.at(0u));
        if (g.ld32(handle) == 0)
            return finish();
        g.st32(frame.at(0u), handle);
        g.st32(frame.at(4u), 0u);
        callAt(0x1FF460u); // NotifyAndRelease
        return finish();
    }

    setReg(ctx, 2, g.ld32(menu + 0x274u));
    ctx->f[12] = ctx->f[20];
    if (g.ld32(menu + 0x274u) == 0)
        return finish();
    setReg(ctx, 4, menu);
    setReg64(ctx, 5, step);
    callAt(0x1AE9B0u); // UseSlot_1AE9B0
    const uint64_t toggle = callAt(0x1B3888u); // Global339230
    // PS2RECOMP-QUIRK: the step range tests are signed 64-bit (slti on the whole register).
    const int64_t s = static_cast<int64_t>(step);
    if (step == toggle)
    {
        setReg(ctx, 2, s < 8 ? 1u : 0u);
        setReg(ctx, 4, menu);
        callAt(0x1C02C0u); // Toggle_1C02C0
        return finish();
    }
    setReg(ctx, 2, s < 4 ? 1u : 0u);
    if (s >= 8 || s < 4)
        return finish();
    setReg(ctx, 4, menu);
    setReg64(ctx, 5, step);
    callAt(0x1BF368u); // PickDirection_1BF368
    finish();
}
