// 0x1C5CB8 ScrollSlotMenu_1C5CB8(menu, step, amount f12): input of the slot menu drawn by DrawSlotMenu_1C58B8 (five
// slots of 0x44 bytes: rectangles +0x264 (normal) and +0x274 (picked), picked +0x28C, hidden +0x290, shown +0x298;
// held +0x3BC with slot +0x3B8, 6 for none; marker +0x3B4; part +0x3CC told through its method +0x50).
// - Step 0 with the cursor off (+0x3C0 == 0): a pending caption (+0x3C8) is closed instead (+0x3C8 = 0, mode +0x3E4
//   = 2). With nothing held, the first slot (in order) that is shown and not hidden, or picked and not hidden, whose
//   damped rectangle (DampFloats4_1B22E8) holds the marker (Call1B70F0IfSet) is taken: it becomes hidden and held
//   and the part is told 0; a picked one is only taken when CanStart_1C6398(menu, slot, 0) allows it (it is then
//   un-picked), else the part is told 3 and the search goes on. With a slot held: when the marker is within reach
//   of the slot's place (table 0x69EF88, 12 bytes: x, y, reach; DampPair_1B22E8, V2dLength24EAD0) and
//   CanStart(menu, slot, 1) allows it, the slot is placed (picked, not hidden, nothing held) and StartWhenAllSet
//   decides; when that does not start, the part is told 2. Otherwise, when the marker is below y 195 the slot is put
//   back (shown, not picked or hidden, nothing held, part told 1), else the part is told 3.
// - Steps 1 and 3 with a slot held and no caption put the slot back the same way (part told 1); step 1 then ends.
// - Other steps (and step 0 with the cursor on) scroll the marker (Scroll_1B6F20(marker, step, amount)).
// Unless a caption is up, the step then goes to the slot (UseSlot_1AE9B0(menu, step, amount)).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1C5CB8, ScrollSlotMenu_1C5CB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t menuReg = reg64(ctx, 4), stepReg = reg64(ctx, 5);
    const uint32_t menu = arg(ctx, 0);
    const float amount = ctx->f[12];
    const Frame frame(ctx, 0xC0);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0x80}, {22, 0x40}, {16, 0xA0}, {17, 0x90}, {19, 0x70}, {20, 0x60}, {21, 0x50}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    g.stf(frame.at(0xB0u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    setReg64(ctx, 18, menuReg);
    setReg64(ctx, 22, stepReg);
    ctx->f[20] = amount;
    const uint32_t sp = frame.at(0u);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t places = 0x69EF88u;

    // tells the part +0x3CC (its method +0x50) with a1 = what
    const auto tellPart = [&](uint32_t what) {
        const uint32_t part = g.ld32(menu + 0x3CCu);
        setReg(ctx, 6, part);
        setReg(ctx, 5, what);
        const uint32_t vt = g.ld32(part + 0x34u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0x54u));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
        callAt(g.ld32(vt + 0x54u));
    };
    // unless a caption is up, the step goes to the slot
    const auto useSlot = [&]() {
        setReg(ctx, 2, g.ld32(menu + 0x3C8u));
        if (g.ld32(menu + 0x3C8u) != 0)
            return;
        setReg64(ctx, 4, menuReg);
        setReg64(ctx, 5, stepReg);
        ctx->f[12] = amount;
        callAt(0x1AE9B0u); // UseSlot_1AE9B0(menu, step, amount)
    };
    // puts the held slot back: shown, not picked or hidden, nothing held (a1 = 1 for the part)
    const auto putBack = [&](bool s0IsOne) {
        const uint32_t off = mult(g.ld32(menu + 0x3B8u), 0x44u);
        setReg(ctx, 2, off);
        if (s0IsOne)
            setReg(ctx, 16, 1u);
        setReg(ctx, 7, 6u);
        setReg(ctx, 5, 1u);
        const uint32_t at = menu + off;
        setReg(ctx, 3, at);
        g.st32(at + 0x28Cu, 0u);
        setReg(ctx, 2, at);
        g.st32(at + 0x290u, 0u);
        g.st32(menu + 0x3BCu, 0u);
        const uint32_t off2 = mult(g.ld32(menu + 0x3B8u), 0x44u);
        setReg(ctx, 3, off2);
        setReg(ctx, 2, off2 + menu);
        g.st32(off2 + menu + 0x298u, 1u);
        g.st32(menu + 0x3B8u, 6u);
    };
    // the damped rectangle (four ints at rect) at sp, and whether it holds the marker
    const auto rectHoldsMarker = [&](uint32_t entry, uint32_t rect) {
        setReg(ctx, 4, sp + 0x10u);
        setReg(ctx, 6, 0x10u);
        setReg(ctx, 5, 0u);
        callAt(0x3124F4u); // memset(rect, 0, 16)
        setReg(ctx, 3, entry);
        setReg(ctx, 4, sp);
        setReg(ctx, 2, entry);
        const float x = cvtsw(static_cast<int32_t>(g.ld32(rect)));
        setReg(ctx, 6, entry);
        setReg(ctx, 7, entry);
        const float w = cvtsw(static_cast<int32_t>(g.ld32(rect + 8u)));
        setReg(ctx, 5, sp + 4u);
        const float h = cvtsw(static_cast<int32_t>(g.ld32(rect + 0xCu)));
        setReg(ctx, 6, sp + 8u);
        const float y = cvtsw(static_cast<int32_t>(g.ld32(rect + 4u)));
        ctx->f[3] = x, ctx->f[2] = w, ctx->f[0] = h, ctx->f[1] = y;
        g.stf(sp + 0x10u, x);
        g.stf(sp + 0x18u, w);
        g.stf(sp + 0x14u, y);
        g.stf(sp + 0x1Cu, h);
        const uint64_t first = g.ldu64(sp + 0x10u), second = g.ldu64(sp + 0x18u);
        setReg64(ctx, 2, first);
        setReg64(ctx, 3, second);
        g.stu64(sp, first);
        g.stu64(sp + 8u, second);
        setReg(ctx, 7, sp + 0xCu);
        callAt(0x1B3680u); // DampFloats4_1B22E8(&x, &y, &w, &h)
        setReg(ctx, 4, g.ld32(menu + 0x3B4u));
        setReg(ctx, 5, sp);
        return callAt(0x1B70C8u) != 0; // Call1B70F0IfSet(marker, rect)
    };
    // takes slot i: hidden and held, part told 0
    const auto take = [&](uint32_t i, uint32_t hiddenAt) {
        setReg(ctx, 2, 1u);
        setReg(ctx, 5, 0u);
        g.st32(hiddenAt, 1u);
        g.st32(menu + 0x3BCu, 1u);
        g.st32(menu + 0x3B8u, i);
    };

    const uint32_t step = static_cast<uint32_t>(stepReg);
    const auto other = [&](uint32_t a0) { // steps other than 0 (and step 0 with the cursor on)
        setReg(ctx, 4, a0);
        setReg(ctx, 3, 0u);
        bool back = false;
        if (step == 1u || (setReg(ctx, 2, 3u), step == 3u))
        {
            const uint32_t held = g.ld32(menu + 0x3B8u);
            setReg(ctx, 2, held ^ 6u);
            if (held != 6u)
            {
                const uint32_t caption = g.ld32(menu + 0x3C8u);
                setReg(ctx, 2, caption);
                setReg(ctx, 3, caption != 0 ? 0u : 1u);
                back = caption == 0;
            }
        }
        setReg(ctx, 4, 0x44u);
        if (!back)
        {
            setReg(ctx, 2, g.ld32(menu + 0x3C8u));
            if (g.ld32(menu + 0x3C8u) != 0)
                return;
            setReg(ctx, 4, g.ld32(menu + 0x3B4u));
            setReg64(ctx, 5, stepReg);
            ctx->f[12] = amount;
            callAt(0x1B6F20u); // Scroll_1B6F20(marker, step, amount)
            useSlot();
            return;
        }
        putBack(true);
        tellPart(1u);
        if (step == 1u)
            return;
        useSlot();
    };

    const auto body = [&]() {
        if (step != 0)
        {
            other(1u);
            return;
        }
        setReg(ctx, 2, g.ld32(menu + 0x3C0u));
        if (g.ld32(menu + 0x3C0u) != 0)
        {
            other(1u);
            return;
        }
        setReg(ctx, 2, g.ld32(menu + 0x3C8u));
        if (g.ld32(menu + 0x3C8u) != 0)
        {
            setReg(ctx, 2, 2u);
            g.st32(menu + 0x3C8u, 0u);
            g.st32(menu + 0x3E4u, 2u);
            return;
        }
        setReg(ctx, 2, 2u);
        setReg(ctx, 2, g.ld32(menu + 0x3BCu));
        setReg(ctx, 4, sp);
        if (g.ld32(menu + 0x3BCu) == 0)
        {
            // nothing held: look for a slot under the marker
            for (uint32_t i = 0; i < 5; ++i)
            {
                const uint32_t off = 0x44u * i, entry = menu + off;
                const uint32_t pickedAt = menu + 0x28Cu + off, hiddenAt = menu + 0x290u + off;
                setReg(ctx, 20, i);
                setReg(ctx, 19, pickedAt);
                setReg(ctx, 21, pickedAt);
                setReg(ctx, 16, off);
                setReg(ctx, 17, hiddenAt);
                const uint32_t picked = g.ld32(pickedAt);
                setReg(ctx, 2, picked);
                if (picked == 0)
                {
                    setReg(ctx, 2, g.ld32(hiddenAt));
                    if (g.ld32(hiddenAt) != 0)
                    {
                        setReg(ctx, 2, g.ld32(pickedAt));
                        continue;
                    }
                    setReg(ctx, 2, entry);
                    setReg(ctx, 3, g.ld32(entry + 0x298u));
                    setReg(ctx, 4, sp + 0x10u);
                    if (g.ld32(entry + 0x298u) == 0)
                    {
                        setReg(ctx, 2, g.ld32(pickedAt));
                        continue;
                    }
                    const bool holds = rectHoldsMarker(entry, entry + 0x264u);
                    setReg(ctx, 2, 1u);
                    if (holds)
                    {
                        take(i, hiddenAt);
                        tellPart(0u);
                        return;
                    }
                    continue;
                }
                setReg(ctx, 2, g.ld32(hiddenAt));
                if (g.ld32(hiddenAt) != 0)
                    continue;
                const bool holds = rectHoldsMarker(entry, entry + 0x274u);
                setReg(ctx, 5, i);
                if (!holds)
                    continue;
                setReg64(ctx, 4, menuReg);
                setReg(ctx, 6, 0u);
                const uint64_t can = callAt(0x1C6398u); // CanStart_1C6398(menu, slot, 0)
                setReg(ctx, 5, 3u);
                if (can != 0)
                {
                    take(i, hiddenAt);
                    g.st32(pickedAt, 0u);
                    tellPart(0u);
                    return;
                }
                tellPart(3u);
            }
            setReg(ctx, 20, 5u);
            setReg(ctx, 19, menu + 0x28Cu + 0x154u);
            setReg(ctx, 21, menu + 0x28Cu + 0x154u);
            setReg(ctx, 16, 0x154u);
            setReg(ctx, 17, menu + 0x290u + 0x154u);
            useSlot();
            return;
        }

        // a slot is held: place it, put it back or keep it
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 8u);
        setReg(ctx, 17, 0xCu);
        callAt(0x3124F4u); // memset(delta, 0, 8)
        const uint32_t place = mult(g.ld32(menu + 0x3B8u), 0xCu) + places;
        setReg(ctx, 16, places);
        setReg(ctx, 3, place);
        g.stu64(sp + 0x20u, g.ldu64(place));
        const uint64_t lo = g.ld32(sp + 0x20u), hi = g.ld32(sp + 0x24u);
        setReg64(ctx, 2, lo);
        setReg64(ctx, 4, hi << 32 | lo);
        callAt(0x1B37C0u); // DampPair_1B22E8(x, y as one 64-bit value)
        const uint64_t pair = reg64(ctx, 2);
        setReg64(ctx, 3, pair & 0xFFFFFFFFu);
        setReg64(ctx, 2, pair >> 32);
        g.st32(sp + 0x10u, static_cast<uint32_t>(pair));
        g.st32(sp + 0x14u, static_cast<uint32_t>(pair >> 32));
        const uint32_t marker = g.ld32(menu + 0x3B4u);
        setReg(ctx, 2, marker);
        ctx->f[2] = g.ldf(sp + 0x14u);
        ctx->f[1] = sub_s(g.ldf(marker), g.ldf(sp + 0x10u));
        g.stf(sp, ctx->f[1]);
        ctx->f[0] = sub_s(g.ldf(marker + 4u), ctx->f[2]);
        g.stf(sp + 4u, ctx->f[0]);
        setReg(ctx, 4, sp);
        callAt(0x24EAD0u); // V2dLength24EAD0
        const uint32_t held = g.ld32(menu + 0x3B8u);
        setReg(ctx, 5, held);
        const uint32_t heldPlace = mult(held, 0xCu) + places;
        setReg(ctx, 2, heldPlace - places);
        setReg(ctx, 17, heldPlace);
        ctx->f[1] = g.ldf(heldPlace + 8u);
        setReg64(ctx, 4, menuReg);
        if (lt_s(ctx->f[0], ctx->f[1]))
        {
            setReg(ctx, 6, 1u);
            const uint64_t can = callAt(0x1C6398u); // CanStart_1C6398(menu, slot, 1)
            setReg(ctx, 3, 0x44u);
            if (can != 0)
            {
                const uint32_t off = mult(g.ld32(menu + 0x3B8u), 0x44u);
                setReg(ctx, 5, 1u);
                setReg(ctx, 6, 6u);
                setReg(ctx, 4, off);
                setReg(ctx, 2, off + menu);
                g.st32(off + menu + 0x290u, 0u);
                setReg64(ctx, 4, menuReg);
                g.st32(menu + 0x3BCu, 0u);
                const uint32_t off2 = mult(g.ld32(menu + 0x3B8u), 0x44u);
                setReg(ctx, 7, off2);
                setReg(ctx, 2, off2 + menu);
                g.st32(off2 + menu + 0x28Cu, 1u);
                g.st32(menu + 0x3B8u, 6u);
                if (callAt(0x1C6418u) == 0) // StartWhenAllSet_1C6418(menu)
                    tellPart(2u);
                useSlot();
                return;
            }
        }
        const uint32_t marker2 = g.ld32(menu + 0x3B4u);
        setReg(ctx, 2, marker2);
        setReg(ctx, 1, 0x43430000u);
        ctx->f[1] = 195.0f;
        ctx->f[0] = g.ldf(marker2 + 4u);
        setReg(ctx, 4, 0x44u);
        if (lt_s(195.0f, ctx->f[0]))
        {
            const uint32_t off = mult(g.ld32(menu + 0x3B8u), 0x44u);
            setReg(ctx, 6, 1u);
            setReg(ctx, 7, 6u);
            setReg(ctx, 2, off);
            setReg(ctx, 5, 1u);
            const uint32_t at = menu + off;
            setReg(ctx, 3, at);
            g.st32(at + 0x28Cu, 0u);
            setReg(ctx, 2, at);
            g.st32(at + 0x290u, 0u);
            g.st32(menu + 0x3BCu, 0u);
            const uint32_t off2 = mult(g.ld32(menu + 0x3B8u), 0x44u);
            setReg(ctx, 3, off2);
            setReg(ctx, 2, off2 + menu);
            g.st32(off2 + menu + 0x298u, 1u);
            g.st32(menu + 0x3B8u, 6u);
            tellPart(1u);
            return;
        }
        tellPart(3u);
        useSlot();
    };
    body();

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
    ctx->f[20] = g.ldf(frame.at(0xB0u));
    retVoid(ctx);
}
