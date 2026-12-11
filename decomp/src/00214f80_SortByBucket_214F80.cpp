// 0x214F80 SortByBucket(table): sorts the table's 6-byte entries (+0x48; the count is the u16 at +8 of the header
// at +0x44) into 64 buckets in place, bucket = (first u16 + second u16) & 0x3F. For each bucket in turn, its start
// (+0x5C + 8 * bucket) is where the entries not placed yet begin; every later entry in that bucket is swapped to the
// front (through a 6-byte copy on the stack) and the bucket's count (+0x60 + 8 * bucket) goes up. Returns the
// address of the last count, or 0 with no header.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x214F80, SortByBucket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    const uint32_t temp = frame.at(0);

    const uint32_t header = g.ld32(table + 0x44u);
    if (header == 0)
        return ret(ctx, 0);
    int32_t left = g.ld16(header + 8u);
    uint32_t next = g.ld32(table + 0x48u);
    uint32_t countAt = 0;
    for (uint32_t bucket = 0; bucket < 64; ++bucket)
    {
        countAt = table + 0x60u + 8u * bucket;
        g.st32(table + 0x5Cu + 8u * bucket, next);
        g.st32(countAt, 0);
        uint32_t entry = next;
        for (int32_t n = left; n > 0; --n, entry += 6)
        {
            if (((g.ld16(entry) + g.ld16(entry + 2u)) & 0x3Fu) != bucket)
                continue;
            if (entry != next)
            {
                g.stu32(temp, g.ldu32(next));
                g.st16(temp + 4u, g.ld16(next + 4u));
                g.stu32(next, g.ldu32(entry));
                g.st16(next + 4u, g.ld16(entry + 4u));
                g.stu32(entry, g.ldu32(temp));
                g.st16(entry + 4u, g.ld16(temp + 4u));
            }
            g.st32(countAt, g.ld32(countAt) + 1u);
            next += 6;
        }
        left -= static_cast<int32_t>(g.ld32(countAt));
    }
    ret(ctx, countAt);
}
