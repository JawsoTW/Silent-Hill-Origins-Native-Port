// 0x306230 RadixExchangeSort (first, last, size, keyOffset, topBit t0): sorts the records first .. last (inclusive, size bytes
// each) by the 32-bit key at keyOffset, one bit at a time from topBit down (MSB radix exchange). Each pass moves records
// with the bit clear to the front by swapping whole words (records under 4 bytes are never swapped; trailing bytes of
// sizes that are not a multiple of 4 stay put). The upper part is pushed on a stack in the 0x190-byte frame (here a local
// array) and the lower part is done next, but only parts of at least 6 records are split further. As in the game the
// first left scan of a pass reads first's key before checking the bounds. Returns 1 (the last bounds test)
#include "decomp_d.h"

PS2X_DECOMP(0x306230, RadixExchangeSort, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    struct Range { uint32_t first, last, bit; };
    const uint32_t size = arg(ctx, 2), keyOffset = arg(ctx, 3);
    const uint32_t minSpan = size * 4 + size; // a part is split again only if it has at least 6 records
    Range stack[40];
    int depth = 0;
    stack[depth++] = {arg(ctx, 0), arg(ctx, 1), reg(ctx, 8)};
    auto key = [&](uint32_t rec) { return g.ld32(rec + keyOffset); };
    while (depth > 0)
    {
        const Range r = stack[--depth];
        uint32_t first = r.first, last = r.last, bit = r.bit;
        for (;;)
        {
            const uint32_t nextBit = bit >> 1;
            uint32_t left = first, right = last;
            bool checkBounds = false; // the very first left scan reads first's key unchecked
            for (;;)
            {
                bool crossed = false;
                for (;;) // find a record with the bit set from the left
                {
                    if (checkBounds && right < left) { crossed = true; break; }
                    checkBounds = true;
                    if (key(left) & bit) break;
                    left += size;
                }
                if (crossed) break;
                for (;;) // and one with the bit clear from the right
                {
                    if (!(key(right) & bit)) break;
                    right -= size;
                    if (right < left) { crossed = true; break; }
                }
                if (crossed) break;
                if (size >= 4)
                {
                    uint32_t a = left, b = right, n = size;
                    do
                    {
                        const uint32_t wa = g.ld32(a), wb = g.ld32(b);
                        g.st32(b, wa);
                        g.st32(a, wb);
                        a += 4; b += 4; n -= 4;
                    } while (n >= 4);
                }
                left += size;
                right -= size;
            }
            if (nextBit == 0)
                break;
            const uint32_t upperFirst = right + size;
            if (!(last < upperFirst + minSpan))
                stack[depth++] = {upperFirst, last, nextBit};
            const uint32_t lowerLast = left - size;
            if (lowerLast < first + minSpan)
                break;
            last = lowerLast;
            bit = nextBit;
        }
    }
    ret(ctx, 1);
}
