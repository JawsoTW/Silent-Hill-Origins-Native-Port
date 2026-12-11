// 0x247440 ClearPendingQueue(): the ring queue at 0x5C1180 = {in use +0, last +4 (-1 = empty), first +8, size +0x10,
// entries +0x14 (12 bytes each, object +0)}: if it is in use and not empty, every entry from first through last
// (wrapping at size) that holds an object has the object's +0x58 (past the offset at gp-0x6F04) and the entry's
// object cleared; then first = last = -1. Always: the words at 0x6B4138 and 0x5C11A4 = 0. Returns 0x5C1180.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x247440, ClearPendingQueue, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = 0x5C1180u;
    if (g.ld32(q) != 0)
    {
        if (g.ld32(q + 4) != 0xFFFFFFFFu)
        {
            uint32_t i = g.ld32(q + 8) - 1;
            do
            {
                ++i;
                if (i == g.ld32(q + 0x10))
                    i = 0;
                const uint32_t off = i * 0xCu;
                const uint32_t obj = g.ld32(off + g.ld32(q + 0x14));
                const uint32_t gpOff = g.ld32(reg(ctx, 28) - 0x6F04u);
                if (obj != 0)
                {
                    g.st32(obj + gpOff + 0x58, 0);
                    g.st32(off + g.ld32(q + 0x14), 0);
                }
            } while (i != g.ld32(q + 4));
        }
        g.st32(q + 8, 0xFFFFFFFFu);
        g.st32(q + 4, 0xFFFFFFFFu);
    }
    g.st32(0x6B4138u, 0);
    g.st32(q + 0x24, 0);
    ret(ctx, q);
}
