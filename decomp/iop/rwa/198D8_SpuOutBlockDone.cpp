// rwa 0x198D8 SpuOutBlockDone(a0, a1, Object *o): ring 1 (p + 0x80) finished a block; queues the next one. With p =
// o + 0x40: when stopping (flag 8 at +0x240), flushing (0x800) or in play state 4 or 5, the silent shared buffer
// (+0x204) goes to ring 1, and when stopping to ring 2 as well (counted at +0x23C). In states 6 and 7 (state 6
// first moves the play position +0x74 on by +0x208): while the request's data isn't used up (+0x64 below the
// length +0x5C, or the block budget +0x7C below +0x64 + 0x200) the current request (slot +0x4C of +0x44) must be
// filled (bit 31; else +0x64 = 0 and the silent buffer is queued). Its block (+0x4 base + length * +0x48 + offset
// +0x60) is queued as is when 16-byte aligned, else copied to the bounce buffer +0x38; a block past the budget or
// the request's end is cut and padded with zeroes there. At a request's end the next loop (+0x48, of +0x68)
// starts, and after the last one the request's 16-byte trailer (+0xC) is copied to +0x6C, its bit 31 cleared and
// the slot index moves on (wrapping at +0x58). v0 is left as the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BufferRingSubmit = 0xE5B8;

IOP_DECOMP(rwa, 0x198D8, SpuOutBlockDone)
{
    const uint32_t o = arg(c, 2);
    frame(c, 0x28);
    const uint32_t p = o + 0x40;
    const uint32_t flags = ld16(c, o + 0x240);
    uint32_t state = 0;
    if ((flags & 8) || (flags & 0x800) || (state = ld32(c, o + 0x68)) == 4 || state == 5)
    {
        call(c, mod(c, BufferRingSubmit), p + 0x80, ld32(c, p + 0x204));
        if (ld16(c, o + 0x240) & 8)
        {
            call(c, mod(c, BufferRingSubmit), p + 0xCC, ld32(c, p + 0x204));
            st16(c, o + 0x23C, ld16(c, o + 0x23C) + 1);
        }
        return;
    }
    if (state != 6 && state != 7)
        return;
    uint32_t used = ld32(c, p + 0x64) + 0x200;
    uint32_t block = ld32(c, p + 0x204);
    if (state == 6)
        st32(c, p + 0x74, ld32(c, p + 0x74) + ld32(c, p + 0x208));
    const uint32_t length = ld32(c, p + 0x5C);
    if (ld32(c, p + 0x64) < length || ld32(c, p + 0x7C) < used)
    {
        const uint32_t r = ld32(c, ld32(c, p + 0x44) + ld32(c, p + 0x4C) * 4);
        if ((ld32(c, r) & 0x80000000u) == 0)
        {
            st32(c, p + 0x64, 0);
            call(c, mod(c, BufferRingSubmit), p + 0x80, ld32(c, p + 0x204));
            return;
        }
        const uint32_t offset = ld32(c, p + 0x60);
        block = ld32(c, r + 4) + length * ld32(c, p + 0x48) + offset;
        st32(c, p + 0x60, offset + 0x200);
        const uint32_t budget = ld32(c, p + 0x7C);
        if (budget < used)
        {
            const uint32_t tail = used - budget, head = 0x200 - tail;
            used = 0x200;
            if (tail == 0)
                block = ld32(c, p + 0x204);
            else if (head != 0)
            {
                call(c, mod(c, stub::memset), ld32(c, p + 0x38), 0, head);
                call(c, mod(c, stub::memcpy), ld32(c, p + 0x38) + head, block, tail);
                block = ld32(c, p + 0x38);
                st32(c, p + 0x60, tail);
            }
        }
        else if (ld32(c, p + 0x5C) < ld32(c, p + 0x60))
        {
            const uint32_t over = ld32(c, p + 0x60) - ld32(c, p + 0x5C), keep = 0x200 - over;
            if (keep == 0)
                block = ld32(c, p + 0x204);
            else
            {
                call(c, mod(c, stub::memcpy), ld32(c, p + 0x38), block, keep);
                call(c, mod(c, stub::memset), ld32(c, p + 0x38) + keep, 0, over);
                block = ld32(c, p + 0x38);
            }
            st32(c, p + 0x48, ld32(c, p + 0x48) + 1);
            st32(c, p + 0x60, 0);
            if (ld32(c, p + 0x48) == ld32(c, p + 0x68))
            {
                st32(c, p + 0x48, 0);
                const uint32_t slot = ld32(c, p + 0x44) + ld32(c, p + 0x4C) * 4;
                call(c, mod(c, stub::memcpy), p + 0x6C, ld32(c, ld32(c, slot) + 0xC), 0x10);
                const uint32_t done = ld32(c, ld32(c, p + 0x44) + ld32(c, p + 0x4C) * 4);
                st32(c, done, ld32(c, done) & 0x7FFFFFFFu);
                st32(c, p + 0x4C, ld32(c, p + 0x4C) + 1);
                if (ld32(c, p + 0x4C) == ld32(c, p + 0x58))
                    st32(c, p + 0x4C, 0);
            }
        }
        else if (block & 0xF)
        {
            call(c, mod(c, stub::memcpy), ld32(c, p + 0x38), block, 0x200);
            block = ld32(c, p + 0x38);
        }
    }
    st32(c, p + 0x64, used);
    call(c, mod(c, BufferRingSubmit), p + 0x80, block);
}
