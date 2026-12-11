// 0x18DF60 LoadEntries_18DF60(owner, list, src): asks src how many entries of kind 0x699478 it has
// (Call1F5340Kind2 0x1F4D48 into a stack word), then for each makes a 0x6C-byte entry (Alloc 0x2023C0 with 2; byte
// +0 and +0x28 = 0, +0x50 = 6, +0x54 = 0x12, the other words +0x24 / +0x4C / +0x58..+0x68 = 0), fills it
// (Call1F53D0Kind8 0x1F4E70)(src, index, entry, &word) and appends it to list {count +0, head +4, tail +8} in a
// 12-byte link {entry, next +4, prev +8} (Alloc 0x202160). Nothing when src or list is null.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18DF60, LoadEntries_18DF60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t list64 = reg64(ctx, 5), src64 = reg64(ctx, 6);
    const uint32_t list = arg(ctx, 1), src = arg(ctx, 2);
    const Frame frame(ctx, 0x80);
    if (src64 == 0)
        return retVoid(ctx);
    setReg(ctx, 5, 0x6A0000u);
    if (list64 == 0)
        return retVoid(ctx);
    const uint32_t count = frame.at(0), word = frame.at(4);
    g.st32(count, 0);
    call(rdram, ctx, runtime, 0x1F4D48u, {src, 0x699478u, count});
    if (g.ld32(count) == 0)
        return retVoid(ctx);
    uint32_t index = 0, length = 0;
    do
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x6C, 2});
        g.st32(word, 0);
        g.st32(entry + 0x24, 0);
        g.st32(entry + 0x4C, 0);
        g.st32(entry + 0x50, 6);
        g.st32(entry + 0x54, 0x12);
        for (uint32_t off = 0x58; off <= 0x68; off += 4)
            g.st32(entry + off, 0);
        g.st8(entry, 0);
        g.st8(entry + 0x28, 0);
        call(rdram, ctx, runtime, 0x1F4E70u, {src, index, entry, word});
        const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xC});
        setReg(ctx, 4, link);
        const uint32_t tail = g.ld32(list + 8);
        g.st32(link, entry);
        g.st32(link + 8, tail);
        g.st32(link + 4, 0);
        if (tail != 0)
            g.st32(tail + 4, link);
        if (g.ld32(list + 4) == 0)
            g.st32(list + 4, link);
        length = g.ld32(list) + 1;
        ++index;
        g.st32(list + 8, link);
        g.st32(list, length);
    } while (index < g.ld32(count));
    ret(ctx, length);
}
