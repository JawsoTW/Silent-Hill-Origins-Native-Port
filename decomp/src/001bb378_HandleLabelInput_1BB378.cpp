// 0x1BB378 HandleLabelInput(menu, button, amount f12): handles a button on a label menu. While the capture +0x360
// has a first word, the button goes to it: the toggle button (Global339230 0x1B3888) confirms (Confirm_1BE6C0),
// the current one (Global339234 0x1B3898) releases (Call1FF460_6B43C8 0x1BE7A8), 4 counts down (CountDown2C 0x1BCA28)
// and 5 steps on (NextStep_1BCAB8). Otherwise, unless the label box +0x35C is blending (+0xDC), the slot is used
// (UseSlot_1AE9B0) for buttons 4 and 5 and the current one, and buttons 0..11 go through the table at 0x69D570:
// 0 picks (Pick_1BE3C0), 6 leaves (Leave_1BC3D0), 7 advances (Advance_1BC300), 10 / 11 are keys (Key_1BDF70).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BB378, HandleLabelInput, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint64_t button = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    g.stf(frame.at(0x30u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg64(ctx, 16, button);
    setReg(ctx, 17, menu);
    ctx->f[20] = ctx->f[12];
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ctx->f[20] = g.ldf(frame.at(0x30u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const auto onCapture = [&](uint32_t fn) {
        setReg(ctx, 4, g.ld32(menu + 0x360u));
        callAt(fn);
    };

    bool toCapture = g.ld32(g.ld32(menu + 0x360u)) != 0;
    setReg(ctx, 3, g.ld32(menu + 0x360u));
    setReg(ctx, 2, g.ld32(g.ld32(menu + 0x360u)));
    if (!toCapture)
    {
        const uint32_t box = g.ld32(menu + 0x35Cu);
        setReg(ctx, 2, box);
        setReg(ctx, 3, g.ld32(box + 0xDCu));
        if (g.ld32(box + 0xDCu) != 0)
        {
            setReg(ctx, 2, g.ld32(menu + 0x360u));
            setReg(ctx, 3, g.ld32(g.ld32(menu + 0x360u)));
            return finish(); // the capture has no first word here
        }
        // buttons 4 and 5 by the low word only (addiu then sltiu)
        const bool fourOrFive = static_cast<uint32_t>(button) - 4u < 2u;
        ctx->f[12] = ctx->f[20];
        bool useSlot = fourOrFive;
        if (!fourOrFive)
            useSlot = button == callAt(0x1B3898u); // Global339234
        if (useSlot)
        {
            ctx->f[12] = ctx->f[20];
            setReg(ctx, 4, menu);
            setReg64(ctx, 5, button);
            callAt(0x1AE9B0u); // UseSlot_1AE9B0
        }
        setReg(ctx, 2, 0x6A0000u);
        if (button >= 12u)
            return finish();
        const uint32_t entry = 0x69D570u + (static_cast<uint32_t>(button) << 2);
        setReg(ctx, 2, 0x69D570u);
        setReg(ctx, 3, entry);
        setReg(ctx, 4, g.ld32(entry));
        setReg(ctx, 4, menu);
        switch (button)
        {
        case 0: callAt(0x1BE3C0u); break; // Pick_1BE3C0
        case 6: callAt(0x1BC3D0u); break; // Leave_1BC3D0
        case 7: callAt(0x1BC300u); break; // Advance_1BC300
        case 10: setReg(ctx, 5, 0xAu); callAt(0x1BDF70u); break; // Key_1BDF70
        case 11: setReg(ctx, 5, 0xBu); callAt(0x1BDF70u); break;
        default: setReg(ctx, 4, g.ld32(entry)); break; // the table's own exit
        }
        return finish();
    }

    // the capture has the buttons
    if (button == callAt(0x1B3888u)) // Global339230
        onCapture(0x1BE6C0u);         // Confirm_1BE6C0
    else if (button == callAt(0x1B3898u)) // Global339234
        onCapture(0x1BE7A8u);              // Call1FF460_6B43C8
    else if (setReg(ctx, 2, 4u), button == 4u)
        onCapture(0x1BCA28u); // CountDown2C
    else if (setReg(ctx, 2, 5u), button == 5u)
        onCapture(0x1BCAB8u); // NextStep_1BCAB8
    finish();
}
