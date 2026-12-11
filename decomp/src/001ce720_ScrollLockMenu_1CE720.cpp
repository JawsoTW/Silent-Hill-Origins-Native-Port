// 0x1CE720 ScrollLockMenu_1CE720(menu, step, amount f12): input of the lock drawn by DrawLockMenu_1CE2E0 (four
// buttons of 0x14 bytes at 0x6A0498 with their face +0x10; five dials of 0x30 bytes at 0x6A04E8 with their place at
// +0x10 and reach at +0x18; dial states +0x26C; a face held +0x280 with the face +0x284, 5 for none; part +0x264 told
// through its method +0x50). Nothing happens once the lock is open (+0x268).
// - Step 3 with a face held drops it (+0x280 = 0, +0x284 = 5, part told 0) and ends there; otherwise the step goes
//   to the slot first (UseSlot_1AE9B0(menu, step, amount)).
// - Step 1 with a face held drops it the same way and ends.
// - Step 0 with nothing held: the first button under the marker (+0x260, its damped rectangle, Call1B70F0IfSet)
//   gives its face (+0x280 = 1, +0x284 = face, part told 0) and ends; otherwise the first dial within reach of the
//   marker (DampPair_1B22E8, V2dLength24EAD0) that is not in state 5 is picked up: its face is held, the dial goes
//   to state 5 and the part is told 1, and it ends.
// - Step 0 with a face held: a button under the marker showing the same face takes it back (part told 0, nothing
//   held) and ends. Otherwise each dial within reach gets the face: SetSlotIfState5_1CED80(menu, face, dial) and,
//   when that took it, the part is told 1 and nothing is held; else SetSlot26CAfterVcall264_1CEDB0(menu, face,
//   dial); CheckSlots26CThenVcall_1CEE28(menu) runs after either.
// Steps that do not end on the way scroll the marker (Scroll_1B6F20(marker, step, amount)) when there is one.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1CE720, ScrollLockMenu_1CE720, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t menuReg = reg64(ctx, 4), stepReg = reg64(ctx, 5);
    const uint32_t menu = arg(ctx, 0), step = arg(ctx, 1);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xF0);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0xC0}, {30, 0x50}, {16, 0xD0}, {18, 0xB0}, {19, 0xA0}, {20, 0x90}, {21, 0x80}, {22, 0x70}, {23, 0x60}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0xE0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[31], 8);
    setReg64(ctx, 17, menuReg);
    setReg64(ctx, 30, stepReg);
    ctx->f[20] = amount;
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const uint32_t buttons = 0x6A0498u, buttonsEnd = 0x6A04E8u, places = 0x6A04F8u;

    // tells the part +0x264 (its method +0x50) with a1 = what
    const auto tellPart = [&](uint32_t what) {
        const uint32_t part = g.ld32(menu + 0x264u);
        setReg(ctx, 6, part);
        setReg(ctx, 5, what);
        const uint32_t vt = g.ld32(part + 0x34u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0x54u));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        callAt(g.ld32(vt + 0x54u));
    };
    // drops the held face: nothing held, part told 0
    const auto drop = [&]() {
        g.st32(menu + 0x280u, 0u);
        g.st32(menu + 0x284u, 5u);
        tellPart(0u);
    };
    // whether the button rectangle at entry (damped, DampFloats4_1B22E8) holds the marker
    const auto buttonUnderMarker = [&](uint32_t entry) {
        setReg(ctx, 4, sp);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x10u);
        callAt(0x3124F4u); // memset(rect, 0, 16)
        const float x = g.ldf(entry), y = g.ldf(entry + 4u), w = g.ldf(entry + 8u), h = g.ldf(entry + 0xCu);
        ctx->f[3] = x, ctx->f[2] = y, ctx->f[1] = w, ctx->f[0] = h;
        setReg(ctx, 4, sp);
        setReg(ctx, 5, sp + 4u);
        setReg(ctx, 6, sp + 8u);
        setReg(ctx, 7, sp + 0xCu);
        g.stf(sp, x);
        g.stf(sp + 4u, y);
        g.stf(sp + 8u, w);
        g.stf(sp + 0xCu, h);
        callAt(0x1B3680u); // DampFloats4_1B22E8(&x, &y, &w, &h)
        setReg(ctx, 4, g.ld32(menu + 0x260u));
        setReg(ctx, 5, sp);
        return callAt(0x1B70C8u) != 0; // Call1B70F0IfSet(marker, rect)
    };
    // whether the marker is within reach of the dial place at place (x, y as one 64-bit value; reach at +8)
    const auto dialInReach = [&](uint32_t place, uint32_t copyAt) {
        setReg(ctx, 4, sp);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 8u);
        callAt(0x3124F4u); // memset(delta, 0, 8)
        g.stu64(copyAt, g.ldu64(place));
        const uint64_t lo = g.ld32(copyAt), hi = g.ld32(copyAt + 4u);
        setReg64(ctx, 2, lo);
        setReg64(ctx, 4, hi << 32 | lo);
        callAt(0x1B37C0u); // DampPair_1B22E8(x, y as one 64-bit value)
        const uint64_t pair = reg64(ctx, 2);
        setReg64(ctx, 3, pair & 0xFFFFFFFFu);
        setReg64(ctx, 2, pair >> 32);
        g.st32(sp + 0x10u, static_cast<uint32_t>(pair));
        g.st32(sp + 0x14u, static_cast<uint32_t>(pair >> 32));
        const uint32_t marker = g.ld32(menu + 0x260u);
        setReg(ctx, 2, marker);
        ctx->f[2] = g.ldf(sp + 0x14u);
        ctx->f[1] = sub_s(g.ldf(marker), g.ldf(sp + 0x10u));
        g.stf(sp, ctx->f[1]);
        ctx->f[0] = sub_s(g.ldf(marker + 4u), ctx->f[2]);
        g.stf(sp + 4u, ctx->f[0]);
        setReg(ctx, 4, sp);
        callAt(0x24EAD0u); // V2dLength24EAD0
        ctx->f[1] = g.ldf(place + 8u);
        return lt_s(ctx->f[0], ctx->f[1]);
    };

    // false: the step ends here; true: the marker is scrolled
    const auto body = [&]() -> bool {
        setReg(ctx, 2, g.ld32(menu + 0x268u));
        if (g.ld32(menu + 0x268u) != 0)
            return false;
        setReg(ctx, 2, 3u);
        if (step == 3u)
        {
            setReg(ctx, 2, g.ld32(menu + 0x280u));
            if (g.ld32(menu + 0x280u) != 0)
            {
                setReg(ctx, 2, 5u);
                drop();
                return false;
            }
            setReg(ctx, 2, 5u);
        }
        setReg64(ctx, 4, menuReg);
        setReg64(ctx, 5, stepReg);
        ctx->f[12] = amount;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step, amount)
        setReg(ctx, 2, 1u);
        if (step != 0)
        {
            if (step != 1u)
            {
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                return true;
            }
            setReg(ctx, 2, g.ld32(menu + 0x280u));
            if (g.ld32(menu + 0x280u) == 0)
            {
                setReg(ctx, 2, 5u);
                setReg(ctx, 4, g.ld32(menu + 0x260u));
                return true;
            }
            setReg(ctx, 2, 5u);
            drop();
            return false;
        }
        setReg(ctx, 2, g.ld32(menu + 0x280u));
        if (g.ld32(menu + 0x280u) == 0)
        {
            // nothing held: a button gives its face, or a dial gives up its face
            setReg(ctx, 2, 0x6A0000u);
            setReg(ctx, 21, sp + 4u);
            setReg(ctx, 23, buttons);
            setReg(ctx, 20, sp + 8u);
            setReg(ctx, 19, sp + 0xCu);
            for (uint32_t off = 0; buttons + off < buttonsEnd; off += 0x14u)
            {
                setReg(ctx, 16, buttons + off);
                setReg(ctx, 22, off);
                setReg(ctx, 18, off);
                const bool under = buttonUnderMarker(buttons + off);
                setReg(ctx, 3, 0x6A0000u);
                if (under)
                {
                    tellPart(0u);
                    setReg(ctx, 2, buttons + off);
                    setReg(ctx, 3, 1u);
                    const uint32_t face = g.ld32(buttons + off + 0x10u);
                    setReg(ctx, 4, face);
                    g.st32(menu + 0x280u, 1u);
                    g.st32(menu + 0x284u, face);
                    return false;
                }
                setReg(ctx, 16, buttons + off + 0x14u);
                setReg(ctx, 3, buttonsEnd);
                setReg(ctx, 2, buttons + off + 0x14u < buttonsEnd ? 1u : 0u);
                setReg(ctx, 22, off + 0x14u);
            }
            setReg(ctx, 2, places);
            setReg(ctx, 16, menu + 0x26Cu);
            setReg(ctx, 22, 0u);
            for (uint32_t i = 0; i < 5; ++i)
            {
                const uint32_t place = places + 0x30u * i, stateAt = menu + 0x26Cu + 4u * i;
                setReg(ctx, 21, place);
                setReg(ctx, 19, place + 8u);
                setReg(ctx, 16, stateAt);
                setReg(ctx, 20, stateAt);
                const bool near = dialInReach(place, sp + 0x20u);
                setReg(ctx, 22, i + 1u);
                if (near)
                {
                    const uint32_t state = g.ld32(stateAt);
                    setReg(ctx, 2, state);
                    setReg(ctx, 18, 5u);
                    if (state != 5u)
                    {
                        g.st32(menu + 0x284u, state);
                        tellPart(1u);
                        g.st32(stateAt, 5u);
                        setReg(ctx, 2, 1u);
                        g.st32(menu + 0x280u, 1u);
                        return false;
                    }
                }
                setReg(ctx, 2, i + 1u < 5u ? 1u : 0u);
            }
            setReg(ctx, 21, places + 0xF0u);
            setReg(ctx, 19, places + 0xF8u);
            setReg(ctx, 16, menu + 0x280u);
            setReg(ctx, 20, menu + 0x280u);
            setReg(ctx, 4, g.ld32(menu + 0x260u));
            return true;
        }

        // a face held: give it back to its button, or to the dials in reach
        setReg(ctx, 21, sp + 4u);
        setReg(ctx, 20, sp + 8u);
        setReg(ctx, 18, buttonsEnd);
        setReg(ctx, 19, sp + 0xCu);
        for (uint32_t at = buttons; at < buttonsEnd; at += 0x14u)
        {
            setReg(ctx, 16, at);
            const bool under = buttonUnderMarker(at);
            setReg(ctx, 16, at + 0x14u);
            if (under)
            {
                const uint32_t held = g.ld32(menu + 0x284u);
                setReg(ctx, 3, held);
                setReg(ctx, 2, g.ld32(at + 0x10u));
                if (held == g.ld32(at + 0x10u))
                {
                    tellPart(0u);
                    setReg(ctx, 2, 5u);
                    g.st32(menu + 0x280u, 0u);
                    g.st32(menu + 0x284u, 5u);
                    return false;
                }
            }
            setReg(ctx, 2, at + 0x14u < buttonsEnd ? 1u : 0u);
            if (at + 0x14u < buttonsEnd)
                setReg(ctx, 4, sp);
        }
        setReg(ctx, 2, places);
        setReg(ctx, 16, 0u);
        for (uint32_t i = 0; i < 5; ++i)
        {
            const uint32_t place = places + 0x30u * i;
            setReg(ctx, 19, place);
            setReg(ctx, 18, place + 8u);
            const bool near = dialInReach(place, sp + 0x30u);
            if (near)
            {
                setReg(ctx, 5, g.ld32(menu + 0x284u));
                setReg64(ctx, 4, menuReg);
                setReg(ctx, 6, i);
                const uint64_t took = callAt(0x1CED80u); // SetSlotIfState5_1CED80(menu, face, dial)
                setReg(ctx, 5, 1u);
                if (took != 0)
                {
                    tellPart(1u);
                    setReg(ctx, 2, 5u);
                    g.st32(menu + 0x280u, 0u);
                    g.st32(menu + 0x284u, 5u);
                }
                else
                {
                    setReg(ctx, 5, g.ld32(menu + 0x284u));
                    setReg64(ctx, 4, menuReg);
                    setReg(ctx, 6, i);
                    callAt(0x1CEDB0u); // SetSlot26CAfterVcall264_1CEDB0(menu, face, dial)
                }
                setReg64(ctx, 4, menuReg);
                callAt(0x1CEE28u); // CheckSlots26CThenVcall_1CEE28(menu)
            }
            setReg(ctx, 16, i + 1u);
            setReg(ctx, 18, place + 0x38u);
            setReg(ctx, 2, i + 1u < 5u ? 1u : 0u);
        }
        setReg(ctx, 19, places + 0xF0u);
        setReg(ctx, 4, g.ld32(menu + 0x260u));
        return true;
    };
    if (body())
    {
        const uint32_t marker = static_cast<uint32_t>(reg64(ctx, 4));
        setReg64(ctx, 5, stepReg);
        if (marker != 0)
        {
            ctx->f[12] = amount;
            callAt(0x1B6F20u); // Scroll_1B6F20(marker, step, amount)
        }
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x40u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xE0u));
    retVoid(ctx);
}
