// 0x246F40 ReleaseQueueSlot246F40(owner) (frees an owner's slot in the 12 byte entry ring at 0x5C1180): the owner's
// record is at owner + *(0x6B416C), its slot pointer at +0x58. With the ring on (+0: entries +0x14, head +4,
// tail +8, size +0x10, marks +0x2C / +0x30) the slot's first word is cleared, the marks naming it become -1,
// and when it is the head (or the tail) the head moves back (the tail forward), wrapping at the size, past the
// free entries until a used one or the other end; a ring whose head entry is then free is emptied (head and tail
// -1). With the ring off, the callback at +0x38 is called with the owner while it has a slot. Either way the
// slot pointer is cleared, and the ring's current owner (+0x24) too when it is this one; v0 is the old +0x24.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x246F40, ReleaseQueueSlot246F40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ring = 0x5C1180u;
    const uint64_t owner64 = reg64(ctx, 4);
    const uint32_t owner = static_cast<uint32_t>(owner64);
    const uint32_t recordOffset = g.ld32(0x6B416Cu);
    const uint32_t record = owner + recordOffset;
    auto entryUsed = [&](uint32_t index) { return g.ld32(index * 12u + g.ld32(ring + 0x14u)) != 0; };

    if (g.ld32(ring) != 0)
    {
        const uint32_t slot = g.ld32(record + 0x58u);
        if (slot != 0)
        {
            g.st32(slot, 0);
            const uint32_t index =
                static_cast<uint32_t>(static_cast<int32_t>((slot - g.ld32(ring + 0x14u)) * 0xAAAAAAABu) >> 2);
            if (index == g.ld32(ring + 0x2Cu))
                g.st32(ring + 0x2Cu, 0xFFFFFFFFu);
            if (index == g.ld32(ring + 0x30u))
                g.st32(ring + 0x30u, 0xFFFFFFFFu);
            const uint32_t head = g.ld32(ring + 4u);
            if (index == head)
            {
                const uint32_t tail = g.ld32(ring + 8u);
                if (index != tail && !entryUsed(index))
                {
                    for (;;) // the head steps back (wrapping) past free entries, stopping at the tail
                    {
                        uint32_t h = g.ld32(ring + 4u);
                        if (h == 0)
                        {
                            g.st32(ring + 4u, g.ld32(ring + 0x10u));
                            h = g.ld32(ring + 4u);
                        }
                        h -= 1u;
                        g.st32(ring + 4u, h);
                        if (h == tail || entryUsed(h))
                            break;
                    }
                }
            }
            else if (index == g.ld32(ring + 8u))
            {
                if (head != index && !entryUsed(index))
                {
                    const uint32_t stop = head;
                    const uint32_t size = g.ld32(ring + 0x10u);
                    for (;;) // the tail steps forward (wrapping) past free entries, stopping at the head
                    {
                        uint32_t t = g.ld32(ring + 8u) + 1u;
                        g.st32(ring + 8u, t);
                        if (t == size)
                            g.st32(ring + 8u, 0);
                        t = g.ld32(ring + 8u);
                        if (stop == t || entryUsed(t))
                            break;
                    }
                }
            }
            if (!entryUsed(g.ld32(ring + 4u))) // the head entry free: the ring is empty
            {
                g.st32(ring + 8u, 0xFFFFFFFFu);
                g.st32(ring + 4u, 0xFFFFFFFFu);
            }
        }
        g.st32(record + 0x58u, 0);
    }
    else
    {
        const uint32_t callback = g.ld32(ring + 0x38u);
        if (callback != 0 && g.ld32(record + 0x58u) != 0)
        {
            setReg(ctx, 5, recordOffset);
            setReg(ctx, 7, ring);
            setReg64(ctx, 4, owner64);
            call(rdram, ctx, runtime, callback);
        }
        g.st32(record + 0x58u, 0);
    }
    const uint32_t current = g.ld32(ring + 0x24u);
    if (owner64 == sext(current)) // beql on the whole registers
        g.st32(ring + 0x24u, 0);
    ret(ctx, current);
}
