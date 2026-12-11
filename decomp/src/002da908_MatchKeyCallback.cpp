// 0x2DA908 MatchKeyCallback (item, search): a list-walk callback: if item->+0 equals search->+4 it stores item in search->+0 and
// returns 0 (stop), else 1 (go on)
#include "decomp_d.h"

PS2X_DECOMP(0x2DA908, MatchKeyCallback, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0), search = arg(ctx, 1);
    if (g.ld32(item) == g.ld32(search + 4))
    {
        g.st32(search, item);
        ret(ctx, 0);
        return;
    }
    ret(ctx, 1);
}
