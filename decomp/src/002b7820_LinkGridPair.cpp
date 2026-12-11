// 0x2B7820 LinkGridPair (grid, cell, other, arg): takes a free pair record (grid+0x981C, 0x14 bytes, free list at grid+0xC00E), files it
// under cell's slot for other (grid+0x9820 + cell*0x14 + other*2) and sets it to (other << 20 | cell << 10 | 0x3FF) with
// eight empty halfwords (0x83FF). Then walks the chain that slot held (grid+0x881E / +0x8820 words: flags+index, next):
// live entries (0x8000) are asked 0x2B65A0 for a sub-slot of the new record and linked into it, then 0x2B6468 decides to
// bump the sub-slot's count (+0x400, up to 0x7C00) or clear the entry's live bit; other entries are chained to the record
#include "decomp_d.h"

PS2X_DECOMP(0x2B7820, LinkGridPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0);
    const uint32_t grid = arg(ctx, 0), cell = arg(ctx, 1) & 0xFFFF, other = arg(ctx, 2) & 0xFFFF, extra = arg(ctx, 3);
    const uint32_t sp = frame.at(0);
    const uint32_t hi = grid + 0x8000;
    const uint32_t index = g.ld16(hi + 0x400E), recOff = index * 0x14;
    const uint32_t record = hi + 0x181C + recOff, slots = hi + 0x1820;
    const uint32_t slot = slots + cell * 0x14 + other * 2;
    const uint32_t nextFree = g.ld16(record), held = g.ld16(slot);
    g.st16(hi + 0x400E, nextFree);
    uint32_t cur = held & 0x3FF;
    g.st16(slot, index);
    g.st32(record, other << 20 | cell << 10 | 0x3FF);
    for (uint32_t i = 0; i < 8; ++i)
        g.st16(slots + recOff + i * 2, 0x83FF);
    setReg(ctx, 2, slots + recOff);
    const uint32_t links = hi + 0x20, flagsAt = hi + 0x81E, nextAt = hi + 0x820;
    while (cur != 0x3FF)
    {
        const uint32_t flags = flagsAt + cur * 4, nextLink = nextAt + cur * 4;
        const uint32_t v = g.ld16(flags), entry = v & 0x3FF, next = g.ld16(nextLink);
        if (v & 0x8000)
        {
            const uint32_t obj = grid + entry * 32;
            const uint32_t sub = jal(rdram, ctx, runtime, 0x2B65A0u, {sp, obj, extra}) & 0xFFFF;
            const uint32_t subAt = slots + recOff + sub * 2;
            const uint32_t was = g.ld16(subAt) & 0x3FF;
            g.st16(nextLink, was);
            g.st16(subAt, (g.ld16(subAt) & 0xFC00) | cur);
            g.st16(links + entry * 2, index << 6 | (sub & 0x3F));
            if (jal(rdram, ctx, runtime, 0x2B6468u, {obj, sp, was, links + entry * 2}) != 0)
            {
                const uint32_t n = g.ld16(subAt);
                setReg(ctx, 2, n + 0x400);
                if ((n & 0x7C00) != 0x7C00)
                    g.st16(subAt, n + 0x400);
            }
            else
            {
                setReg(ctx, 2, g.ld16(flags) & 0x7FFF);
                g.st16(flags, g.ld16(flags) & 0x7FFF);
            }
        }
        else
        {
            const uint32_t first = g.ld16(record) & 0x3FF, word = g.ld32(record);
            g.st16(nextLink, first);
            g.st32(record, (word & 0xFFFFFC00u) | cur);
            setReg(ctx, 2, index << 6 | 0x3F);
            g.st16(links + entry * 2, index << 6 | 0x3F);
        }
        cur = next;
    }
    retVoid(ctx);
}
