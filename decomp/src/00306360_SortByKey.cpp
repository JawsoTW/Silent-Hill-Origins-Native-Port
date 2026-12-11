// 0x306360 SortByKey (base, count, size, keyOff): insertion sort of count records of size bytes on the unsigned word key at
// keyOff: each record moves down, swapping whole words with the one before it (size / 4 of them, a remainder
// under 4 bytes is never swapped), while its key (read once) is below that one's. As in the game there is no
// check for the start of the array (the walk stops at the first record whose key isn't larger)
#include "decomp_d.h"

PS2X_DECOMP(0x306360, SortByKey, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 2), keyOff = arg(ctx, 3);
    uint32_t left = arg(ctx, 1) - 1;
    if (left == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t rec = arg(ctx, 0) + size;
    do
    {
        const uint32_t key = g.ld32(rec + keyOff);
        for (uint32_t prev = rec - size; key < g.ld32(prev + keyOff); prev -= size)
        {
            if (size >= 4)
            {
                uint32_t a = prev, b = prev + size;
                for (uint32_t n = size; n >= 4; n -= 4, a += 4, b += 4)
                {
                    const uint32_t wa = g.ld32(a), wb = g.ld32(b);
                    g.st32(b, wa);
                    g.st32(a, wb);
                }
            }
        }
        rec += size;
    } while (--left != 0);
    ret(ctx, 0); // v0 is left as the last key compare (sltu), which ended the walk: 0
}
