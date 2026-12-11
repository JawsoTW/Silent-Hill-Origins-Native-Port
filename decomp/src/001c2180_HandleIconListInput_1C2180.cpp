// 0x1C2180 HandleIconListInput(menu, step): input of an icon list menu (see ResetIconList 0x1C1BF8).
// - step 4 (up): when scrolled (+0x26C > 0) it scrolls back one (+0x264 = the node's previous, +0x8), redraws
//   (ScrollIcons_1C2490(menu, 0)), shows the up arrow +0x2B4 (method +0xF8 with 1), lets go of the holder at 0x6B4398
//   and sets +0x2BC = 1, +0x2C4 = 0, returning 1; at the top it lets go of 0x6B43B0, hides the up arrow, clears
//   +0x2BC/+0x2C4 and puts the arrow back at y +0x2D8.
// - step 5 (down): the same the other way (before the last item, count +0x270 - 1; next node +4; ScrollIcons(menu, 1);
//   down arrow +0x2B8; holder 0x6B4390; +0x2C0 / +0x2C8; y +0x2DC).
// - step 0 (pick): with items, tells the named part 0x69DE08 of the owner +0x44 (method +0xC8) the current item, sends
//   8 to +0x40 (method +0x50 with 1.0) and lets go of the holder at 0x6B43B8; with no items it lets go of 0x6B43C0.
// - step 8: nothing; any other step uses the menu's slot (UseSlot_1AE9B0(menu, step)).
// Letting go of a holder: unless it is the shared one at 0x701A70 or empty, NotifyAndRelease(&{holder, 0}).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C2180, HandleIconListInput, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const int64_t step = static_cast<int64_t>(reg64(ctx, 5)); // the switch tests the whole register
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg(ctx, 16, menu);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u), sharedAt = 0x701A70u;

    // lets go of the holder at `at`; reg is the register the game loads it into (a0 or a1)
    const auto release = [&](uint32_t at, int reg) {
        const uint32_t holder = g.ld32(at);
        setReg(ctx, reg, holder);
        if (reg == 4)
            setReg(ctx, 2, g.ld32(sharedAt));
        else
            setReg(ctx, 3, g.ld32(sharedAt));
        if (holder == g.ld32(sharedAt))
            return false;
        setReg(ctx, 2, g.ld32(holder));
        if (g.ld32(holder) == 0)
            return false;
        g.st32(sp, holder);
        setReg(ctx, 4, sp);
        g.st32(sp + 4u, 0u);
        callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
        return true;
    };
    const auto showPart = [&](uint32_t partAt, uint32_t show) {
        const uint32_t part = g.ld32(partAt);
        setReg(ctx, 6, part);
        setReg(ctx, 5, show);
        const uint32_t vt = g.ld32(part + 0x258u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0xFCu));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xF8u))));
        callAt(g.ld32(vt + 0xFCu));
    };
    // one step up (dir 0) or down (dir 1)
    const auto scrollStep = [&](bool down) {
        const uint32_t scroll = g.ld32(menu + 0x26Cu);
        const bool can = down ? static_cast<int32_t>(scroll) < static_cast<int32_t>(g.ld32(menu + 0x270u) - 1u)
                              : static_cast<int32_t>(scroll) > 0;
        setReg(ctx, down ? 3 : 2, scroll);
        setReg(ctx, 2, down ? scroll + 1u : scroll - 1u);
        const uint32_t arrowAt = menu + (down ? 0x2B8u : 0x2B4u);
        const uint32_t onAt = menu + (down ? 0x2C0u : 0x2BCu), offAt = menu + (down ? 0x2C8u : 0x2C4u);
        if (can)
        {
            const uint32_t first = g.ld32(menu + 0x264u);
            setReg(ctx, 3, first);
            g.st32(menu + 0x26Cu, down ? scroll + 1u : scroll - 1u);
            setReg(ctx, 4, menu);
            setReg(ctx, 5, down ? 1u : 0u);
            const uint32_t next = g.ld32(first + (down ? 4u : 8u));
            setReg(ctx, 2, next);
            g.st32(menu + 0x264u, next);
            callAt(0x1C2490u); // ScrollIcons_1C2490(menu, down)
            showPart(arrowAt, 1u);
            setReg(ctx, 3, 0x700000u);
            release(down ? 0x6B4390u : 0x6B4398u, 4);
            setReg(ctx, 2, 1u);
            g.st32(offAt, 0u);
            g.st32(onAt, 1u);
            return;
        }
        setReg(ctx, 4, 0x700000u);
        release(0x6B43B0u, 5);
        showPart(arrowAt, 0u);
        ctx->f[0] = g.ldf(menu + (down ? 0x2DCu : 0x2D8u));
        const uint32_t arrow = g.ld32(arrowAt);
        setReg(ctx, 2, arrow);
        g.st32(onAt, 0u);
        g.st32(offAt, 0u);
        g.stf(arrow + 4u, ctx->f[0]);
    };

    if (step == 4)
        scrollStep(false);
    else if (step == 5)
        scrollStep(true);
    else if (step == 0)
    {
        setReg(ctx, 2, g.ld32(menu + 0x270u));
        setReg(ctx, 5, 0x6A0000u);
        if (g.ld32(menu + 0x270u) != 0)
        {
            setReg(ctx, 4, g.ld32(menu + 0x44u));
            setReg(ctx, 5, 0x69DE08u);
            const uint32_t part = callAt(0x1B2650u); // SendToNamed_1B2650(owner, 0x69DE08)
            const uint32_t vt = g.ld32(part + 0x258u);
            setReg(ctx, 6, vt);
            const uint32_t first = g.ld32(menu + 0x264u);
            setReg(ctx, 5, g.ld32(first));
            setReg(ctx, 3, g.ld32(vt + 0xCCu));
            setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xC8u))));
            callAt(g.ld32(vt + 0xCCu)); // the part's method +0xC8 (current item)
            const uint32_t target = g.ld32(menu + 0x40u);
            setReg(ctx, 6, target);
            setReg(ctx, 5, 8u);
            setReg(ctx, 1, 0x3F800000u);
            ctx->f[12] = 1.0f;
            const uint32_t tvt = g.ld32(target + 0x258u);
            setReg(ctx, 2, tvt);
            setReg(ctx, 3, g.ld32(tvt + 0x54u));
            setReg(ctx, 4, target + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(tvt + 0x50u))));
            callAt(g.ld32(tvt + 0x54u)); // +0x40's method +0x50 (8, 1.0)
            setReg(ctx, 3, 0x700000u);
            release(0x6B43B8u, 4);
        }
        else
        {
            setReg(ctx, 2, 0x6B0000u);
            setReg(ctx, 4, 0x700000u);
            release(0x6B43C0u, 5);
        }
    }
    else
    {
        setReg64(ctx, 2, static_cast<uint64_t>(step) ^ 8u);
        if (step != 8)
        {
            setReg(ctx, 4, menu);
            callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step)
        }
    }

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    retVoid(ctx); // v0 is whatever is left in it
}
