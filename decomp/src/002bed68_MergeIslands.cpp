// 0x2BED68 MergeIslands (set, a, b, x, y): joins islands a and b (0x28-byte records: +0 rank, +4 size, +8/+0xC member list head/tail,
// +0x10/+0x14/+0x18 count/first/last of one link list, +0x1C/+0x20/+0x24 of another) and appends link x to the first list
// and y to the second (each when given). For a != b the higher rank (b on a tie, its rank then + 1) keeps everything, the
// other record is filled from the set's last record (set+8 + (count-1)*0x28, set+4 counts down) and its members relinked
#include "decomp_d.h"

PS2X_DECOMP(0x2BED68, MergeIslands, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0), a = arg(ctx, 1), x = arg(ctx, 3), y = arg(ctx, 4);
    uint32_t b = arg(ctx, 2);
    // appends link at to the list whose count sits at list (first at +4, last at +8); v0 is left as the new count
    const auto append = [&](uint32_t island, uint32_t list, uint32_t at) {
        const uint32_t n = g.ld32(island + list);
        g.st32(at, 0);
        if (n == 0)
        {
            g.st32(island + list + 4, at);
            g.st32(island + list, 1);
            setReg(ctx, 2, 1);
        }
        else
        {
            const uint32_t last = g.ld32(island + list + 8);
            g.st32(island + list, n + 1);
            g.st32(last, at);
            setReg(ctx, 2, n + 1);
        }
        g.st32(island + list + 8, at);
    };
    if (a == b)
    {
        if (x != 0)
            append(b, 0x10, x);
        if (y != 0)
            append(a, 0x1C, y);
        retVoid(ctx);
        return;
    }
    const uint32_t rankA = g.ld32(a), rankB = g.ld32(b);
    uint32_t keep = a;
    if (!(rankB < rankA))
    {
        keep = b;
        b = a;
        if (rankB == rankA)
            g.st32(keep, rankB + 1);
    }
    const uint32_t gone = b;
    // the gone island's members go after the kept island's
    const uint32_t goneSize = g.ld32(gone + 4);
    g.st32(g.ld32(gone + 8), g.ld32(keep + 8));
    const uint32_t keepSize = g.ld32(keep + 4), goneHead = g.ld32(gone + 8), keepTail = g.ld32(keep + 0xC);
    g.st32(keep + 4, keepSize + goneSize);
    g.st32(keepTail + 8, goneHead);
    const uint32_t goneCount = g.ld32(gone + 0x10), goneTail = g.ld32(gone + 0xC);
    g.st32(goneHead + 4, 0);
    g.st32(keep + 0xC, goneTail);
    // then the two link lists
    for (uint32_t list = 0x10; list <= 0x1C; list += 0xC)
    {
        const uint32_t n = list == 0x10 ? goneCount : g.ld32(gone + list);
        if (n == 0)
            continue;
        const uint32_t have = g.ld32(keep + list);
        if (have == 0)
        {
            const uint32_t first = g.ld32(gone + list + 4);
            g.st32(keep + list, n);
            g.st32(keep + list + 4, first);
        }
        else
        {
            const uint32_t last = g.ld32(keep + list + 8), first = g.ld32(gone + list + 4);
            g.st32(keep + list, have + n);
            g.st32(last, first);
        }
        g.st32(keep + list + 8, g.ld32(gone + list + 8));
    }
    if (x != 0)
        append(keep, 0x10, x);
    if (y != 0)
        append(keep, 0x1C, y);
    // the set's last island moves into the freed record
    const uint32_t count = g.ld32(set + 4) - 1;
    g.st32(set + 4, count);
    if (count == 0)
    {
        ret(ctx, count + 1);
        return;
    }
    const uint32_t last = set + count * 0x28;
    uint64_t words[4];
    for (int i = 0; i < 4; ++i)
        words[i] = g.ldu64(last + 8 + i * 8);
    for (int i = 0; i < 4; ++i)
        g.stu64(gone + i * 8, words[i]);
    g.stu64(gone + 0x20, g.ldu64(last + 0x28));
    g.st32(g.ld32(gone + 8) + 4, gone);
    ret(ctx, last);
}
