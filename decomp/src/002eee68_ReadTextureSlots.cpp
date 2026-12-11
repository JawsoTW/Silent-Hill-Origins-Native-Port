// 0x2EEE68 ReadTextureSlots(stream, unused, offset): reads back what WriteTextureSlots wrote, into the eight slots at
// (the base at gp-0x6F58) + offset + 8: after the chunk (0x249C28(stream, 1, 0, 0)) and the mask word
// (0x249EF8(stream, &mask, 4)), each slot k with bit k set gets 0x2EEC58(stream, &texture); a texture read gives the
// slot 0x276380(0x276338(texture), word +4 of its first word), which is then filled with 0x275570(slot, texture).
// Any failure returns 0, a failed copy first releasing the texture (0x2EF678).
// Then for the words w0 / w1 before the slots (k = 0 / 1): when some slot (from slot 0, each non-empty one with its
// entries 0..+0x2C - 1, at least entry 0) has entry +0x20 (in the table at +0x14 of its first word) equal to k,
// an empty wk becomes 0x24BFD0() (0 returns 0); otherwise a set wk is released (0x24BF90) and cleared.
// Returns stream (0 when the slots' address is 0). 0x70-byte frame: the mask +0, the texture +4, ra +0x10, s4..s0
// +0x20..+0x60. Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EEE68, ReadTextureSlots, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x70);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[5] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 5; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t words = reg(ctx, 6) + g.ld32(gp - 0x6F58u), slots = words + 8u;
    setReg64(ctx, 18, stream);
    setReg(ctx, 20, words);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 5; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        retVoid(ctx);
    };
    setReg(ctx, 5, 1);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x249C28u);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249EF8u);
    setReg(ctx, 17, 0);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    setReg(ctx, 19, 1);
    for (uint32_t k = 0; k < 8u; ++k)
    {
        setReg(ctx, 16, slots + (k & ~1u) * 4u);
        setReg(ctx, 17, k & ~1u);
        if ((g.ld32(sp) & (1u << k)) == 0)
            continue;
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, sp + 4u);
        call(rdram, ctx, runtime, 0x2EEC58u);
        if (reg64(ctx, 2) == 0)
            return finish(0);
        const uint32_t texture = g.ld32(sp + 4u);
        if (texture == 0)
            continue;
        setReg(ctx, 4, texture);
        call(rdram, ctx, runtime, 0x276338u);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg(ctx, 5, g.ld32(g.ld32(g.ld32(sp + 4u)) + 4u));
        call(rdram, ctx, runtime, 0x276380u);
        const uint64_t copy = reg64(ctx, 2);
        g.st32(slots + k * 4u, static_cast<uint32_t>(copy));
        bool ok = copy != 0;
        if (ok)
        {
            setReg(ctx, 5, g.ld32(sp + 4u));
            setReg64(ctx, 4, copy);
            call(rdram, ctx, runtime, 0x275570u);
            ok = reg64(ctx, 2) != 0;
        }
        if (!ok)
        {
            setReg(ctx, 4, g.ld32(sp + 4u));
            call(rdram, ctx, runtime, 0x2EF678u);
            return finish(0);
        }
    }
    setReg(ctx, 19, slots);
    uint64_t a0 = reg64(ctx, 4);
    for (uint32_t k = 0; k < 2u; ++k)
    {
        const uint32_t w = words + k * 4u;
        setReg(ctx, 17, k);
        setReg(ctx, 16, w);
        uint32_t slot = g.ld32(slots), index = 0, entry = 0, found = 0;
        const uint32_t word = g.ld32(w);
        // the search as the game walks it: entry 0 of each non-empty slot is checked before the count is
        bool check = slot != 0, first = true;
        for (;;)
        {
            if (check)
            {
                const uint32_t v = g.ld32(g.ld32(g.ld32(slot) + 0x14u) + entry * 4u + 0x20u);
                if (first)
                    a0 = sext(v);
                if (v == k)
                {
                    found = 1;
                    break;
                }
                if (++entry < g.ld32(slot + 0x2Cu))
                    goto fetch;
                entry = 0;
            }
            ++index;
        fetch:
            if (index >= 8u)
                break;
            slot = g.ld32(slots + index * 4u);
            a0 = sext(entry << 2);
            check = slot != 0;
            first = false;
        }
        setReg64(ctx, 4, a0);
        setReg(ctx, 5, slot);
        setReg(ctx, 6, index);
        setReg(ctx, 7, entry);
        setReg(ctx, 8, word);
        setReg(ctx, 9, found);
        if (found != 0)
        {
            if (word != 0)
                continue;
            call(rdram, ctx, runtime, 0x24BFD0u);
            g.st32(w, reg(ctx, 2));
            if (reg64(ctx, 2) == 0)
                return finish(0);
            a0 = reg64(ctx, 4);
        }
        else if (word != 0)
        {
            setReg(ctx, 4, word);
            call(rdram, ctx, runtime, 0x24BF90u);
            g.st32(w, 0);
            a0 = reg64(ctx, 4);
        }
    }
    finish(words != 0 ? stream : 0);
}
