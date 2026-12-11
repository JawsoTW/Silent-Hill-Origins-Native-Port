// 0x10AE40 SortPairsInsertion(begin, end): 8-byte pairs ordered by their first word (unsigned): fewer than 17
// are left to SortPairsByKey (0x10A208)(begin, end); else that sorts the first 16 and the rest go in one by one,
// moving bigger ones up (the walk down has no lower bound, as in the game); returns what the last step leaves
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10AE40, SortPairsInsertion, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t begin = arg(ctx, 0);
    const uint64_t endWhole = reg64(ctx, 5);
    const uint32_t end = arg(ctx, 1);
    if (static_cast<int32_t>(end - begin) >> 3 < 17)
    {
        call(rdram, ctx, runtime, 0x10A208u);
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x10A208u, {begin, begin + 0x80u});
    uint32_t p = begin + 0x80u;
    if (sext(p) == endWhole)
    {
        retVoid(ctx);
        return;
    }
    uint32_t v0 = 0;
    do
    {
        const uint64_t moving = g.ldu64(p);
        const uint32_t key = static_cast<uint32_t>(moving);
        uint32_t q = p;
        v0 = 0;
        while (key < g.ld32(q - 8))
        {
            g.stu64(q, g.ldu64(q - 8));
            q -= 8;
            v0 = g.ld32(q - 8);
        }
        g.stu64(q, moving);
        p += 8;
    } while (sext(p) != endWhole);
    ret(ctx, v0);
}
