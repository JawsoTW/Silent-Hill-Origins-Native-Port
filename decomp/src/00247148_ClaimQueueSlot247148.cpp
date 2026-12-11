// 0x247148 ClaimQueueSlot247148(owner, claim) (the 12 byte entry ring at 0x5C1180, the partner of 0x246F40): returns 0
// with the ring off (+0). The owner's record is at *owner + *(0x6B416C) (+0x17 has-slot flag, +0x30 size, +0x58 slot).
// claim set: an owner that has a slot returns 1; one fewer than 7 free entries (+0x10 the next entry, counting down)
// or too little room (the next entry's address +4 less the base +0x18, under the size) returns 0. Otherwise every
// queued entry from the tail (+8) on to the head (+4) is dropped (wrapping at +0x10; each owner there loses its slot
// at gp - 0x6F04 +0x58, the current owner +0x24 is cleared when it is one) and head and tail become -1; entry
// +0x10 - 1 becomes the owner's: its address (+4) is the end of the space (the next entry's address, or base +
// length +0x1C for the last of gp - 0x7B00 entries) less the size, its size +8. The slot is the owner's (+0x58,
// flag set); unless the owner's +0x20 has bit 7, a source at owner +4 is uploaded (0x245710(owner, address, 0)). The
// record's GS words +8 (base pointer, bits 0-13) and +0xC (bits 5-18: base + width +0x10) get the address / 64.
// claim clear: an owner with a slot gives it up (entry and slot cleared, +0x24 too when it is this owner); when its
// entry was the next one (+0x10), that moves on past the free entries up to gp - 0x7B00. Both return 1.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x247148, ClaimQueueSlot247148, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0))); // ra comes back from the stack, as in the game
        ret(ctx, v0);
    };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t ring = 0x5C1180u;
    const uint64_t owner64 = reg64(ctx, 4);
    const uint32_t owner = static_cast<uint32_t>(owner64);
    const bool claim = reg64(ctx, 5) != 0;
    const uint32_t record = g.ld32(owner) + g.ld32(0x6B416Cu);
    auto entry = [&](uint32_t index) { return index * 12u + g.ld32(ring + 0x14u); };

    if (g.ld32(ring) == 0)
        return finish(0);

    if (claim)
    {
        if (g.ld8(record + 0x17u) != 0)
            return finish(1);
        const uint32_t next = g.ld32(ring + 0x10u);
        if (next < 7u)
            return finish(0);
        if (g.ld32(next * 12u + g.ld32(ring + 0x14u) + 4u) - g.ld32(ring + 0x18u) < g.ld32(record + 0x30u))
            return finish(0);
        if (g.ld32(ring + 4u) != 0xFFFFFFFFu) // drop everything queued, tail to head
        {
            uint32_t i = g.ld32(ring + 8u) - 1u;
            do
            {
                ++i;
                if (i == g.ld32(ring + 0x10u))
                    i = 0;
                const uint32_t queued = g.ld32(entry(i));
                if (queued != 0)
                {
                    g.st32(queued + g.ld32(gp - 0x6F04u) + 0x58u, 0);
                    if (g.ld32(entry(i)) == g.ld32(ring + 0x24u))
                        g.st32(ring + 0x24u, 0);
                    g.st32(entry(i), 0);
                }
            } while (i != g.ld32(ring + 4u));
        }
        const uint32_t index = g.ld32(ring + 0x10u) - 1u;
        g.st32(ring + 8u, 0xFFFFFFFFu);
        g.st32(ring + 4u, 0xFFFFFFFFu);
        g.st32(index * 12u + g.ld32(ring + 0x14u), owner);
        const uint32_t mine = index * 12u + g.ld32(ring + 0x14u);
        const uint32_t size = g.ld32(record + 0x30u);
        const uint32_t following = g.ld32(ring + 0x10u);
        uint32_t address;
        if (following == g.ld32(gp - 0x7B00u)) // the last entry: up to the end of the space
            address = g.ld32(ring + 0x18u) + g.ld32(ring + 0x1Cu) - size;
        else
            address = g.ld32(following * 12u + g.ld32(ring + 0x14u) + 4u) - size;
        g.st32(mine + 4u, address);
        g.st32(entry(index) + 8u, g.ld32(record + 0x30u));
        g.st32(record + 0x58u, entry(index));
        g.st32(ring + 0x10u, index);
        g.st8(record + 0x17u, 1);
        if ((g.ld8(owner + 0x20u) & 0x80u) == 0 && g.ld32(owner + 4u) != 0)
        {
            setReg(ctx, 2, entry(index)); // the registers as the game leaves them
            setReg(ctx, 3, entry(index));
            setReg(ctx, 7, index * 12u);
            setReg64(ctx, 9, owner64);
            setReg(ctx, 8, ring);
            setReg(ctx, 10, 12);
            setReg(ctx, 11, 0x5C0000u);
            setReg64(ctx, 4, owner64);
            setReg(ctx, 5, g.ld32(entry(index) + 4u));
            setReg(ctx, 6, 0);
            call(rdram, ctx, runtime, 0x245710u);
        }
        const uint32_t block = g.ld32(g.ld32(record + 0x58u) + 4u) >> 6;
        const uint32_t width = g.ld32(record + 0x10u);
        g.st32(record + 8u, (g.ld32(record + 8u) & 0xFFFFC000u) | (block & 0x3FFFu));
        g.st32(record + 0xCu, (g.ld32(record + 0xCu) & 0xFFF8001Fu) | (((block + width) & 0x3FFFu) << 5));
        return finish(1);
    }

    if (g.ld8(record + 0x17u) == 0)
        return finish(1);
    g.st8(record + 0x17u, 0);
    const uint32_t slot = g.ld32(record + 0x58u);
    const uint32_t base = g.ld32(ring + 0x14u);
    g.st32(slot, 0);
    g.st32(record + 0x58u, 0);
    const uint32_t index = static_cast<uint32_t>(static_cast<int32_t>((slot - base) * 0xAAAAAAABu) >> 2);
    if (sext(g.ld32(ring + 0x24u)) == owner64) // bne on the whole registers
        g.st32(ring + 0x24u, 0);
    if (index != g.ld32(ring + 0x10u))
        return finish(1);
    const uint32_t entries = g.ld32(gp - 0x7B00u);
    if (index >= entries || g.ld32(entry(index)) != 0)
        return finish(1);
    for (;;) // the next entry moves on past the free ones
    {
        const uint32_t n = g.ld32(ring + 0x10u) + 1u;
        g.st32(ring + 0x10u, n);
        if (n >= entries || g.ld32(n * 12u + g.ld32(ring + 0x14u)) != 0)
            break;
    }
    finish(1);
}
