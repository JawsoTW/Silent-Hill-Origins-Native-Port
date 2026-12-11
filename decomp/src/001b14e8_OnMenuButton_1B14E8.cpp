// 0x1B14E8 OnMenuButton_1B14E8(menu, button, f12 value): a button's (or stick's) input for a menu that takes it
// (+0xF8 + 4 x button set). Buttons 0..11: with +0xF4 clear, the d-pad (4..7) pushed past 0.1 goes straight to
// HandleMenuInput_1B0540 ({button, value}, 1). Otherwise held bits at +0x28: a release clears the bit (and with
// +0xB0 + 4 x button set queues QueueEvent_1B13B0 while the menu is showing: +0x150 one of 1, 0x10, 0x11, 0x13,
// 0x16); a press that was up posts an event {button, value, 0} to the queue at +0x18; one held queues
// QueueEvent_1B1270. With a stick (+0x2C), buttons 12 / 13 are its x / y: past +0.5 or -0.5 they press bits 17 /
// 18 / 19 / 20, posting {4, 1.0}, {5}, {6}, {7} or queueing 0x11..0x14 the same way, and in the middle release
// both. Without one, other buttons past 0.1 either way go to HandleMenuInput_1B0540 (when +0xF0) or post {button,
// value}. An event the full queue (+4 its size, +8 the count, +0xC the head, +0 the slots) cannot take is deleted
// (OperatorDelete_2022E0); with no queue it is left. v0 and f0 are left as the game leaves them.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B14E8, OnMenuButton_1B14E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), button = arg(ctx, 1);
    const float value = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const uint32_t input = frame.at(0);
    if (g.ld32(menu + 4 * button + 0xF8) == 0)
    {
        setReg(ctx, 2, menu + 4 * button);
        retVoid(ctx);
        return;
    }
    auto handle = [&]() { // straight to the menu
        g.st32(input, button);
        g.stf(input + 4, value);
        call(rdram, ctx, runtime, 0x1B0540u, {menu, input, 1});
        retVoid(ctx);
    };
    auto queueIfShowing = [&](uint32_t queue, uint32_t code) {
        const uint32_t state = g.ld32(menu + 0x150);
        if (state == 1 || state == 0x10 || state == 0x11 || state == 0x13 || state == 0x16)
            call(rdram, ctx, runtime, queue, {menu, code});
        else
            setReg(ctx, 2, 0x16); // (left by the tests)
    };
    // a new event {code, amount, 0} into the ring queue at +0x18, deleted when the queue is full
    auto post = [&](uint32_t code, float amount, bool amountIsOne) {
        const uint32_t event = call(rdram, ctx, runtime, 0x2023C0u, {0xC, 2});
        if (amountIsOne) // (a stick's: f0 and v0 left at the amount and the code)
        {
            ctx->f[0] = 1.0f;
            setReg(ctx, 2, code);
        }
        const uint32_t queue = g.ld32(menu + 0x18);
        g.st32(event, code);
        g.stf(event + 4, amount);
        g.st32(event + 8, 0);
        if (queue == 0)
        {
            retVoid(ctx);
            return;
        }
        const uint32_t count = g.ld32(queue + 8), size = g.ld32(queue + 4);
        if (count != size)
        {
            uint32_t index = g.ld32(queue + 0xC) + count;
            if (static_cast<int32_t>(index) >= static_cast<int32_t>(size))
                index -= size;
            const uint32_t slotAt = g.ld32(queue) + 4 * index;
            g.st32(slotAt, event);
            g.st32(queue + 8, g.ld32(queue + 8) + 1);
            setReg(ctx, 2, slotAt);
        }
        else
            call(rdram, ctx, runtime, 0x2022E0u, {event});
        retVoid(ctx);
    };
    // a stick direction held as a bit: a new push posts code, a held one queues its event
    auto stick = [&](uint32_t bit, uint32_t queued, uint32_t code) {
        const uint32_t bits = g.ld32(menu + 0x28), wasUp = ((bits >> bit) ^ 1) & 1;
        g.st32(menu + 0x28, bits | 1u << bit);
        setReg(ctx, 2, bits | 1u << bit);
        if (wasUp)
        {
            post(code, 1.0f, true);
            return;
        }
        queueIfShowing(0x1B1270u, queued);
        retVoid(ctx);
    };

    if (static_cast<int32_t>(button) >= 0 && static_cast<int32_t>(button) < 12)
    {
        const bool dpad = button >= 4 && button < 8;
        if (g.ld32(menu + 0xF4) == 0 && dpad && setCC(ctx, FPU_C_LT_S(asFloat(0x3DCCCCCDu), value))) // past 0.1
        {
            ctx->f[0] = asFloat(0x3DCCCCCDu);
            handle();
            return;
        }
        const uint32_t bits = g.ld32(menu + 0x28);
        const bool wasUp = ((static_cast<int32_t>(bits) >> button ^ 1) & 1) != 0;
        ctx->f[0] = 0.0f;
        if (setCC(ctx, FPU_C_EQ_S(value, 0.0f))) // released
        {
            g.st32(menu + 0x28, bits & ~(1u << button));
            setReg(ctx, 2, menu + 4 * button);
            if (g.ld32(menu + 4 * button + 0xB0) != 0)
                queueIfShowing(0x1B13B0u, button);
            retVoid(ctx);
            return;
        }
        g.st32(menu + 0x28, bits | 1u << button);
        if (wasUp)
        {
            post(button, value, false);
            return;
        }
        setReg(ctx, 2, bits | 1u << button);
        queueIfShowing(0x1B1270u, button);
        retVoid(ctx);
        return;
    }
    if (g.ld32(menu + 0x2C) != 0) // a stick: 12 its x, 13 its y
    {
        setReg(ctx, 2, 0xD);
        if (button != 12 && button != 13)
        {
            retVoid(ctx);
            return;
        }
        const uint32_t first = button == 12 ? 17u : 19u;
        ctx->f[0] = 0.5f;
        if (setCC(ctx, FPU_C_LT_S(0.5f, value)))
        {
            stick(first, first, first == 17 ? 4u : 6u); // (queued as 0x11 / 0x13)
            return;
        }
        ctx->f[0] = -0.5f;
        if (setCC(ctx, FPU_C_LT_S(value, -0.5f)))
        {
            stick(first + 1, first + 1, first == 17 ? 5u : 7u);
            return;
        }
        const uint32_t bits = g.ld32(menu + 0x28) & ~(1u << first) & ~(1u << (first + 1));
        g.st32(menu + 0x28, bits);
        setReg(ctx, 2, bits);
        retVoid(ctx);
        return;
    }
    ctx->f[0] = asFloat(0x3DCCCCCDu); // 0.1
    if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], value)))
    {
        ctx->f[0] = asFloat(0xBDCCCCCDu);
        if (!setCC(ctx, FPU_C_LT_S(value, ctx->f[0])))
        {
            setReg(ctx, 2, 0xC); // (left by the button tests)
            retVoid(ctx);
            return;
        }
    }
    if (g.ld32(menu + 0xF0) != 0)
    {
        handle();
        return;
    }
    post(button, value, false);
}
