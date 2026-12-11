// 0x245F78 TextureRingLoad245F78(raster, pending) (the texture ring's loader, ring + 0x20: finds GS memory for a
// raster and uploads it there). The ring at 0x5C1180: +4 current slot (-1 none), +8 oldest, +0xC / +0x10 slot count
// (the second wraps the indices), +0x14 the 12-byte slots (owner, address, size), +0x18 / +0x1C arena start / size,
// +0x24 current owner, +0x2C / +0x30 the slots GS contexts 1 / 2 use. The raster's record (raster + *(0x6B416C)):
// +0 / +4 counters, +0x17 "resident" byte, +0x30 bytes needed, +0x36 bit 0 prebuilt, +0x58 its slot.
//   - Not prebuilt with pending set: nothing (returns 0).
//   - Its slot is the current one: with pending, returns the slot index; else counts a use (as 0x245710 does, the
//     queue on the first) and makes it the ring's current owner.
//   - Resident (+0x17): returns that byte.
//   - Room: from the end of the current slot (or the arena start when there is none or it does not fit) to the next
//     slot's address (the arena end after the last). Too little: returns 1.
//   - With pending, slots of owners that went away are dropped from the two contexts first; then the slots from the
//     one after next on are checked against the new range: one in use by a GS context returns its index.
// Then the raster's old slot is let go, 0x245710(raster, address, pending) uploads it, and it takes the next slot
// (slot 0 when the ring is empty): every older slot the new range covers loses its owner (the owner's record, at
// owner + gp - 0x6F04, forgets its slot) and the oldest index moves past them. Returns the ring address, or the
// slot's size (rounded up to 2 KB) for the first one.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x245F78, TextureRingLoad245F78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kSave[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t ring = 0x5C1180u, none = 0xFFFFFFFFu;
    const uint32_t raster = reg(ctx, 4);
    const uint64_t pending = reg64(ctx, 5);
    const uint32_t record = raster + g.ld32(0x6B416Cu);
    auto slotAt = [&](uint32_t index) { return g.ld32(ring + 0x14u) + index * 12u; };
    auto wrap = [&](uint32_t index) { return index == g.ld32(ring + 0x10u) ? 0u : index; };
    auto rounded = [&]() { return (g.ld32(record + 0x30u) + 0x7FFu) & 0xFFFFF800u; };

    if ((g.ld8(record + 0x36u) & 1u) == 0 && pending != 0)
        return finish(0);
    if (const uint32_t mine = g.ld32(record + 0x58u); mine != 0)
    {
        const uint32_t index = static_cast<uint32_t>(static_cast<int32_t>((mine - g.ld32(ring + 0x14u)) * 0xAAAAAAABu) >> 2);
        if (g.ld32(ring + 4u) == index)
        {
            if (pending != 0)
                return finish(sext(index));
            call(rdram, ctx, runtime, 0x326E90u); // interrupts off
            const uint32_t uses = g.ld32(record) + 1u;
            g.st32(record, uses);
            call(rdram, ctx, runtime, 0x326EE0u);
            const uint32_t queued = g.ld32(record + 4u) + 1u;
            setReg64(ctx, 2, 1);
            g.st32(record + 4u, queued);
            if (queued == 1u)
                call(rdram, ctx, runtime, 0x22E5F8u, {record});
            g.st32(ring + 0x24u, raster);
            return finish(reg64(ctx, 2));
        }
    }
    if (const uint8_t resident = g.ld8(record + 0x17u); resident != 0)
        return finish(resident);

    // the room: up to the next slot (or the arena end), from the end of the current one or the arena start
    const uint32_t count = g.ld32(ring + 0x10u);
    const uint32_t limit = count == g.ld32(ring + 0xCu) ? g.ld32(ring + 0x18u) + g.ld32(ring + 0x1Cu) : g.ld32(slotAt(count) + 4u);
    const uint32_t need = g.ld32(record + 0x30u);
    uint32_t start = 0;
    bool fits = false;
    if (const uint32_t cur = g.ld32(ring + 4u); cur != none)
    {
        const uint32_t c = slotAt(cur);
        start = g.ld32(c + 4u) + g.ld32(c + 8u);
        fits = limit - start >= need;
    }
    if (!fits)
    {
        start = g.ld32(ring + 0x18u);
        if (limit - start < need)
            return finish(1);
    }

    uint64_t a3 = sext(need), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9), t2 = reg64(ctx, 10), t3 = reg64(ctx, 11);
    if (pending != 0 && g.ld32(ring + 4u) != none)
    {
        const uint32_t oldest = g.ld32(ring + 8u);
        a3 = sext(oldest);
        for (uint32_t which : {0x2Cu, 0x30u}) // a GS context's slot whose owner went away is dropped
            if (const uint32_t s = g.ld32(ring + which); s != none && g.ld32(slotAt(s)) == 0)
                g.st32(ring + which, none);
        const uint32_t cur = g.ld32(ring + 4u);
        const uint32_t next = wrap(cur + 1u);
        t0 = sext(next);
        uint32_t idx = oldest;
        if (next == oldest)
        {
            if (next == g.ld32(ring + 0x2Cu))
                return finish(sext(g.ld32(ring + 0x2Cu)));
            if (next == g.ld32(ring + 0x30u))
                return finish(sext(g.ld32(ring + 0x30u)));
            idx = wrap(next + 1u);
        }
        const uint32_t newEnd = start + rounded();
        const uint32_t c = slotAt(cur);
        const uint32_t curAddr = g.ld32(c + 4u);
        const bool startBeforeCurEnd = start < curAddr + g.ld32(c + 8u);
        const bool curBeforeStart = curAddr < start;
        t1 = sext(newEnd);
        t2 = sext(ring);
        t3 = startBeforeCurEnd ? 1u : 0u;
        // every slot from idx up to next: one the new range runs into that a GS context uses stops the load
        while (idx != next)
        {
            const uint32_t s = slotAt(idx);
            bool inUse = false;
            if (g.ld32(s) != 0)
            {
                const uint32_t addr = g.ld32(s + 4u);
                bool stop;
                if (curAddr < addr)
                {
                    inUse = (!startBeforeCurEnd && addr < newEnd) || !curBeforeStart;
                    stop = !inUse;
                }
                else
                {
                    inUse = addr < newEnd && !(addr < start);
                    stop = !inUse;
                }
                if (stop)
                    break;
                if (idx == g.ld32(ring + 0x2Cu))
                    return finish(sext(g.ld32(ring + 0x2Cu)));
                if (idx == g.ld32(ring + 0x30u))
                    return finish(sext(g.ld32(ring + 0x30u)));
            }
            idx = wrap(idx + 1u);
        }
        a3 = sext(idx);
    }

    if (const uint32_t mine = g.ld32(record + 0x58u); mine != 0) // let go of the old slot
    {
        g.st32(mine, 0);
        g.st32(record + 0x58u, 0);
    }
    setReg64(ctx, 7, a3);
    setReg64(ctx, 8, t0);
    setReg64(ctx, 9, t1);
    setReg64(ctx, 10, t2);
    setReg64(ctx, 11, t3);
    setReg64(ctx, 6, pending);
    setReg(ctx, 5, start);
    setReg(ctx, 4, raster);
    call(rdram, ctx, runtime, 0x245710u);

    const uint32_t cur = g.ld32(ring + 4u);
    if (cur == none) // the first slot
    {
        const uint32_t slots = g.ld32(ring + 0x14u);
        g.st32(ring + 4u, 0);
        g.st32(ring + 8u, 0);
        g.st32(slots, raster);
        g.st32(record + 0x58u, g.ld32(ring + 0x14u));
        g.st32(g.ld32(ring + 0x14u) + 4u, start);
        const uint32_t size = rounded();
        g.st32(g.ld32(ring + 0x14u) + 8u, size);
        return finish(sext(size));
    }
    const uint32_t next = wrap(cur + 1u);
    if (next == g.ld32(ring + 8u)) // the oldest slot is taken over: its owner forgets it
    {
        const uint32_t owner = g.ld32(slotAt(next));
        const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6F04u);
        if (owner != 0)
        {
            const uint32_t theirs = owner + offset;
            g.st32(g.ld32(theirs + 0x58u), 0);
            g.st32(theirs + 0x58u, 0);
        }
        g.st32(ring + 8u, wrap(g.ld32(ring + 8u) + 1u));
    }
    g.st32(slotAt(next), raster);
    g.st32(record + 0x58u, slotAt(next));
    g.st32(slotAt(next) + 4u, start);
    const uint32_t size = rounded();
    g.st32(slotAt(next) + 8u, size);
    const uint32_t newEnd = start + size;

    // older slots the new range covers lose their owners; the oldest index moves past them
    const uint32_t c = slotAt(cur);
    const uint32_t curAddr = g.ld32(c + 4u);
    const bool curBeforeStart = curAddr < start;
    const bool startBeforeCurEnd = start < curAddr + g.ld32(c + 8u);
    uint32_t s = slotAt(g.ld32(ring + 8u));
    bool compare = g.ld32(s) != 0; // an empty oldest slot is just passed
    if (compare && next == g.ld32(ring + 8u))
    {
        g.st32(ring + 4u, next);
        return finish(sext(ring));
    }
    for (;;)
    {
        if (compare)
        {
            const uint32_t addr = g.ld32(s + 4u);
            if (curAddr < addr)
            {
                if (!((!startBeforeCurEnd && addr < newEnd) || !curBeforeStart))
                    break;
            }
            else if (!(addr < newEnd) || addr < start)
                break;
            if (const uint32_t owner = g.ld32(s); owner != 0)
            {
                const uint32_t theirs = owner + g.ld32(reg(ctx, 28) - 0x6F04u);
                g.st32(g.ld32(theirs + 0x58u), 0);
                g.st32(theirs + 0x58u, 0);
            }
        }
        // the oldest index moves on, past empty slots
        do
        {
            g.st32(ring + 8u, wrap(g.ld32(ring + 8u) + 1u));
            s = slotAt(g.ld32(ring + 8u));
        } while (g.ld32(s) == 0);
        if (next == g.ld32(ring + 8u))
            break;
        compare = true;
    }
    g.st32(ring + 4u, next);
    finish(sext(ring));
}
