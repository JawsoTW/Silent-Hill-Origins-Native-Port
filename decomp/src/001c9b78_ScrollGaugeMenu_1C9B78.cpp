// 0x1C9B78 ScrollGaugeMenu_1C9B78(menu, step, amount f12): input of a menu with a parts panel (+0x274 open, +0x278
// shown; SetPartsState_1C9A28), four gauge slots (0x28 bytes from +0x2B8: +0x2CC kind, +0x2D0 in use, +0x2E0..
// +0x2E8 values; current one +0x3C8), a selector (+0x3A8 into the slot table +0x3CC, 6 for empty) and a mode +0x3C4.
// Nothing happens while +0x26C is set; with +0x398 or +0x3B4 set it only does the last part. Holders let go of are
// 0x6B43B8, 0x6B43C0 and 0x6B4358 (NotifyAndRelease unless shared (0x701A70) or empty).
// - Panel open and shown: step 8 closes it (state 0), step 2 hides it (state [0x274]), and both let go of 0x6B43B8;
//   steps 1 and 3 let go of 0x6B43C0.
// - Panel open, not shown: step 3 shows it (state [0x274]) and lets go of 0x6B43B8; steps 1 and 2 let go of 0x6B43C0;
//   step 0 lets go of 0x6B4358, sets up the sound (SetupChannels_17B250([0x33870C], 1), StartStream_10D908([0x3382F0],
//   0, 1, 1), Get_180F38 when IsSet_180F90) and returns the object at 0x339168 to its page (EndAction_1AFB78(obj, 0,
//   0), +0x244 = +0x240 = 0, SetPage_1B0930(obj, 0, 0, 1, 1)).
// - Panel closed: step 8 opens and shows it (state 1) and lets go of 0x6B43B8, and that is all. Other steps go to the
//   slot (UseSlot_1AE9B0) and then, in mode 0: steps 10/11 move the selector (StepSelector_1CA8D0(menu, 1/0, 1));
//   step 0 shows the panel (Show_1CA0A0(menu, 1)) when the selector's entry is empty, else lets go of 0x6B43C0;
//   step 2 moves the selector back (StepSelector(menu, 1, 0)) unless its entry is empty; step 3 empties a full entry
//   (the part +0x268 told 3 through its method +0x50, the entry 6, the current slot cleared: in use 0, kind 5, values
//   0, current 6), or lets go of 0x6B43C0 when it is empty. In mode 1: step 0 starts the first free slot (+0x2D0 of
//   slots 1..4) whose rectangle (0x69FA00 + 16 * i) holds the marker +0x264 (StartSlot_1CA838, +0x3C8 = slot,
//   Show(menu, 0)); step 3 shows (Show(menu, 0)). In mode 1 the marker is then scrolled (Scroll_1B6F20).
// - Last, when +0x26C and +0x274 are clear and the mode is not 1, steps 13 and 12 store the amount at +0x390 and
//   +0x394.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C9B78, ScrollGaugeMenu_1C9B78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t menuReg = reg64(ctx, 4), stepReg = reg64(ctx, 5);
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xA0);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x70}, {19, 0x50}, {16, 0x80}, {18, 0x60}, {20, 0x40}, {21, 0x30}, {22, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0x90u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg64(ctx, 17, menuReg);
    setReg64(ctx, 19, stepReg);
    ctx->f[20] = amount;
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    enum Next { Return, Tail, ScrollCheck };

    // lets go of the holder whose word is at `at` (v0 = 0x6B0000 and a0 = 0x700000 as the game leaves them); false
    // when it was shared or empty
    const auto release = [&](uint32_t at, int holderReg) {
        setReg(ctx, 2, 0x6B0000u);
        setReg(ctx, 4, 0x700000u);
        const uint32_t holder = g.ld32(at);
        setReg(ctx, holderReg, holder);
        const uint32_t shared = g.ld32(0x701A70u);
        setReg(ctx, holderReg == 5 ? 3 : 2, shared);
        if (holder == shared)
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
    const auto setParts = [&](uint32_t state) {
        setReg64(ctx, 4, menuReg);
        setReg(ctx, 5, state);
        callAt(0x1C9A28u); // SetPartsState_1C9A28(menu, state)
    };
    const auto entryIsEmpty = [&](int reg) {
        const uint32_t at = (g.ld32(menu + 0x3A8u) << 2) + menu;
        setReg(ctx, reg == 2 ? 2 : 3, at);
        const uint32_t x = g.ld32(at + 0x3CCu) ^ 6u;
        setReg(ctx, reg, x);
        return x == 0;
    };
    // lets go of 0x6B43C0 on the way to the scroll check (1C9F44)
    const auto release43C0ThenScroll = [&]() {
        if (!release(0x6B43C0u, 5))
            setReg(ctx, 4, sp);
        return ScrollCheck;
    };

    const auto body = [&]() -> Next {
        setReg(ctx, 2, g.ld32(menu + 0x26Cu));
        if (g.ld32(menu + 0x26Cu) != 0)
            return Return;
        setReg(ctx, 2, g.ld32(menu + 0x398u));
        if (g.ld32(menu + 0x398u) != 0)
            return Tail;
        setReg(ctx, 2, g.ld32(menu + 0x3B4u));
        if (g.ld32(menu + 0x3B4u) != 0)
            return Tail;
        const uint32_t open = g.ld32(menu + 0x274u);
        setReg(ctx, 5, open);
        setReg(ctx, 2, 8u);
        if (open != 0)
        {
            setReg(ctx, 2, g.ld32(menu + 0x278u));
            const bool shown = g.ld32(menu + 0x278u) != 0;
            setReg(ctx, 2, 8u);
            if (shown)
            {
                setReg(ctx, 2, 2u);
                if (step == 8u)
                {
                    g.st32(menu + 0x274u, 0u);
                    setParts(0u);
                    release(0x6B43B8u, 5);
                    return Tail;
                }
                setReg(ctx, 2, 3u);
                if (step == 2u)
                {
                    g.st32(menu + 0x278u, 0u);
                    setParts(open);
                    release(0x6B43B8u, 5);
                    return Tail;
                }
                setReg(ctx, 2, 1u);
                if (step == 3u)
                {
                    release(0x6B43C0u, 5);
                    return Tail;
                }
                if (step != 1u)
                    return Tail;
                release(0x6B43C0u, 5);
                return Tail;
            }
            setReg(ctx, 2, 3u);
            if (step == 3u)
            {
                setReg(ctx, 2, 1u);
                g.st32(menu + 0x278u, 1u);
                setParts(open);
                setReg(ctx, 3, 0x6B0000u);
                setReg(ctx, 4, 0x700000u);
                const uint32_t holder = g.ld32(0x6B43B8u);
                setReg(ctx, 3, holder);
                const uint32_t shared = g.ld32(0x701A70u);
                setReg(ctx, 2, shared);
                if (holder == shared)
                    return Tail;
                setReg(ctx, 2, g.ld32(holder));
                if (g.ld32(holder) == 0)
                    return Tail;
                g.st32(sp, holder);
                setReg(ctx, 4, sp);
                g.st32(sp + 4u, 0u);
                callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
                return Tail;
            }
            setReg(ctx, 2, 1u);
            if (step != 0)
            {
                setReg(ctx, 2, step - 1u < 2u ? 1u : 0u);
                if (step - 1u >= 2u)
                    return Tail;
                release(0x6B43C0u, 5);
                return Tail;
            }
            if (release(0x6B4358u, 5) || true)
                setReg(ctx, 2, 0x340000u);
            setReg(ctx, 5, 1u);
            setReg(ctx, 4, g.ld32(0x33870Cu));
            callAt(0x17B250u); // SetupChannels_17B250([0x33870C], 1)
            setReg(ctx, 2, 0x340000u);
            setReg(ctx, 5, 0u);
            setReg(ctx, 4, g.ld32(0x3382F0u));
            setReg(ctx, 6, 1u);
            setReg(ctx, 7, 1u);
            callAt(0x10D908u); // StartStream_10D908([0x3382F0], 0, 1, 1)
            if (callAt(0x180F90u) != 0) // IsSet_180F90()
                callAt(0x180F38u);      // Get_180F38()
            setReg(ctx, 2, 0x340000u);
            const uint32_t obj = g.ld32(0x339168u);
            setReg(ctx, 16, obj);
            setReg(ctx, 4, obj);
            if (obj == 0)
                return Tail;
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0u);
            callAt(0x1AFB78u); // EndAction_1AFB78(obj, 0, 0)
            g.st32(obj + 0x244u, 0u);
            setReg(ctx, 4, obj);
            g.st32(obj + 0x240u, 0u);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, 0u);
            setReg(ctx, 7, 1u);
            setReg(ctx, 8, 1u);
            callAt(0x1B0930u); // SetPage_1B0930(obj, 0, 0, 1, 1)
            return Tail;
        }

        setReg64(ctx, 4, menuReg);
        if (step == 8u)
        {
            setReg(ctx, 2, 1u);
            g.st32(menu + 0x278u, 1u);
            g.st32(menu + 0x274u, 1u);
            setParts(1u);
            setReg(ctx, 3, 0x6B0000u);
            setReg(ctx, 4, 0x700000u);
            const uint32_t holder = g.ld32(0x6B43B8u);
            setReg(ctx, 3, holder);
            const uint32_t shared = g.ld32(0x701A70u);
            setReg(ctx, 2, shared);
            if (holder == shared)
                return Return;
            setReg(ctx, 2, g.ld32(holder));
            setReg(ctx, 4, sp);
            if (g.ld32(holder) == 0)
                return Return;
            g.st32(sp, holder);
            g.st32(sp + 4u, 0u);
            callAt(0x1FF460u); // NotifyAndRelease(&{holder, 0})
            return Return;
        }
        setReg64(ctx, 5, stepReg);
        ctx->f[12] = amount;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step, amount)
        const uint32_t mode = g.ld32(menu + 0x3C4u);
        setReg(ctx, 3, mode);
        setReg(ctx, 2, 1u);
        if (mode == 0)
        {
            setReg(ctx, 2, 0xBu);
            if (step == 10u || step == 11u)
            {
                setReg64(ctx, 4, menuReg);
                setReg(ctx, 5, step == 10u ? 1u : 0u);
                setReg(ctx, 6, 1u);
                callAt(0x1CA8D0u); // StepSelector_1CA8D0(menu, 1 or 0, 1)
                return ScrollCheck;
            }
            setReg64(ctx, 4, menuReg);
            setReg(ctx, 2, 2u);
            if (step == 0)
            {
                const bool empty = entryIsEmpty(3);
                setReg(ctx, 2, 0x6B0000u);
                if (!empty)
                    return release43C0ThenScroll();
                setReg64(ctx, 4, menuReg);
                setReg(ctx, 5, 1u);
                callAt(0x1CA0A0u); // Show_1CA0A0(menu, 1)
                return ScrollCheck;
            }
            setReg(ctx, 2, 3u);
            if (step == 2u)
            {
                const bool empty = entryIsEmpty(3);
                setReg64(ctx, 4, menuReg);
                if (empty)
                    return ScrollCheck;
                setReg(ctx, 5, 1u);
                setReg(ctx, 6, 0u);
                callAt(0x1CA8D0u); // StepSelector_1CA8D0(menu, 1, 0)
                return ScrollCheck;
            }
            if (step != 3u)
                return ScrollCheck;
            const bool empty = entryIsEmpty(2);
            setReg(ctx, 16, 6u);
            if (empty)
                return release43C0ThenScroll();
            const uint32_t part = g.ld32(menu + 0x268u);
            setReg(ctx, 3, part);
            setReg(ctx, 5, 3u);
            const uint32_t vt = g.ld32(part + 0x34u);
            setReg(ctx, 2, vt);
            setReg(ctx, 6, g.ld32(vt + 0x54u));
            setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
            callAt(g.ld32(vt + 0x54u)); // part->tell(3)
            setReg(ctx, 4, 0x28u);
            setReg(ctx, 5, 5u);
            ctx->f[0] = 0.0f;
            const uint32_t entry = menu + (g.ld32(menu + 0x3A8u) << 2);
            g.st32(entry + 0x3CCu, 6u);
            const uint32_t a = mult(g.ld32(menu + 0x3C8u), 0x28u) + menu;
            g.st32(a + 0x2D0u, 0u);
            const uint32_t b = mult(g.ld32(menu + 0x3C8u), 0x28u) + menu;
            g.st32(b + 0x2CCu, 5u);
            const uint32_t off = mult(g.ld32(menu + 0x3C8u), 0x28u);
            setReg(ctx, 2, off);
            const uint32_t c = menu + off;
            setReg(ctx, 3, c);
            g.stf(c + 0x2E8u, 0.0f);
            setReg(ctx, 4, c);
            g.stf(c + 0x2E4u, 0.0f);
            setReg(ctx, 2, c);
            g.stf(c + 0x2E0u, 0.0f);
            g.st32(menu + 0x3C8u, 6u);
            return ScrollCheck;
        }
        if (mode != 1u)
            return ScrollCheck;
        setReg(ctx, 2, 3u);
        if (step != 0)
        {
            if (step != 3u)
                return ScrollCheck;
            setReg64(ctx, 4, menuReg);
            setReg(ctx, 5, 0u);
            callAt(0x1CA0A0u); // Show_1CA0A0(menu, 0)
            return ScrollCheck;
        }
        // mode 1, step 0: start the first free slot under the marker
        setReg(ctx, 2, 0x6A0000u);
        setReg(ctx, 22, 0x69FA00u);
        setReg(ctx, 21, 0x28u);
        setReg(ctx, 20, menu + 0x2D0u);
        for (uint32_t i = 0;; ++i)
        {
            setReg(ctx, 5, i);
            setReg(ctx, 2, static_cast<int32_t>(i) < 4 ? 1u : 0u);
            setReg(ctx, 16, i + 1u);
            if (static_cast<int32_t>(i) >= 4)
                return ScrollCheck;
            const uint32_t off = mult(i + 1u, 0x28u);
            setReg(ctx, 3, off);
            setReg(ctx, 2, off + menu + 0x2D0u);
            setReg(ctx, 18, i + 1u);
            setReg(ctx, 3, g.ld32(off + menu + 0x2D0u));
            if (g.ld32(off + menu + 0x2D0u) != 0)
                continue;
            setReg(ctx, 4, g.ld32(menu + 0x264u));
            setReg(ctx, 5, (i << 4) + 0x69FA00u);
            const uint64_t under = callAt(0x1B70C8u); // Call1B70F0IfSet(marker, rect)
            setReg64(ctx, 4, menuReg);
            if (under == 0)
                continue;
            setReg(ctx, 5, i + 1u);
            callAt(0x1CA838u); // StartSlot_1CA838(menu, slot)
            g.st32(menu + 0x3C8u, i + 1u);
            setReg64(ctx, 4, menuReg);
            setReg(ctx, 5, 0u);
            callAt(0x1CA0A0u); // Show_1CA0A0(menu, 0)
            return ScrollCheck;
        }
    };

    Next next = body();
    if (next == ScrollCheck)
    {
        const uint32_t marker = g.ld32(menu + 0x264u);
        setReg(ctx, 4, marker);
        setReg(ctx, 2, 1u);
        if (marker != 0)
        {
            const uint32_t mode = g.ld32(menu + 0x3C4u);
            setReg(ctx, 3, mode);
            if (mode == 1u)
            {
                setReg64(ctx, 5, stepReg);
                ctx->f[12] = amount;
                callAt(0x1B6F20u); // Scroll_1B6F20(marker, step, amount)
            }
        }
        next = Tail;
    }
    if (next == Tail)
    {
        setReg(ctx, 2, g.ld32(menu + 0x26Cu));
        if (g.ld32(menu + 0x26Cu) == 0)
        {
            setReg(ctx, 2, g.ld32(menu + 0x274u));
            if (g.ld32(menu + 0x274u) == 0)
            {
                const uint32_t notOne = g.ld32(menu + 0x3C4u) ^ 1u;
                setReg(ctx, 2, notOne);
                if (notOne != 0)
                {
                    setReg(ctx, 2, 0xCu); // the delay slot of the step-13 test
                    if (step == 0xDu)
                        g.stf(menu + 0x390u, amount);
                    else if (step == 0xCu)
                        g.stf(menu + 0x394u, amount);
                }
                else
                    setReg(ctx, 2, 0xDu);
            }
        }
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    ctx->f[20] = g.ldf(frame.at(0x90u));
    retVoid(ctx);
}
