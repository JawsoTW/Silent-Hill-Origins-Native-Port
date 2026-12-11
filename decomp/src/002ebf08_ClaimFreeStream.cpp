// 0x2EBF08 ClaimFreeStream (x, unused, &out): the first of the gp-0x735C entries in the table at gp-0x7360 that is set and whose
// stream e->+0->+0x20 is of kind 1 or 3 (its +0->+0) and not in use (+0x20 is 0) gets +0x20 = 1; out = that entry (or 0);
// returns x
#include "decomp_d.h"

PS2X_DECOMP(0x2EBF08, ClaimFreeStream, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    const uint32_t out = arg(ctx, 2);
    const uint32_t table = g.ld32(0x6BB070u - 0x7360u);
    const int32_t n = static_cast<int32_t>(g.ld32(0x6BB070u - 0x735Cu));
    uint32_t found = 0;
    for (int32_t i = 0; i < n; ++i)
    {
        const uint32_t e = g.ld32(table + i * 4);
        if (e == 0)
            continue;
        const uint32_t s = g.ld32(g.ld32(e) + 0x20);
        const uint32_t kind = g.ld32(g.ld32(s));
        if ((kind == 3 || kind == 1) && g.ld32(s + 0x20) == 0)
        {
            found = e;
            break;
        }
    }
    if (found != 0)
        g.st32(g.ld32(g.ld32(found) + 0x20) + 0x20, 1);
    g.st32(out, found);
    setReg64(ctx, 2, x);
    retVoid(ctx);
}
