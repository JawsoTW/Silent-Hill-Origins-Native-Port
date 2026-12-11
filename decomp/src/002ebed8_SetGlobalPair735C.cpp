// 0x2EBED8 SetGlobalPair735C (obj, unused, pair): the words at gp-0x735C / gp-0x7360 = pair[0] / pair[1], or both 0 for no pair; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EBED8, SetGlobalPair735C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), pair = arg(ctx, 2);
    if (pair == 0)
    {
        g.st32(gp - 0x7360, 0);
        g.st32(gp - 0x735C, 0);
    }
    else
    {
        const uint32_t first = g.ld32(pair), second = g.ld32(pair + 4);
        g.st32(gp - 0x735C, first);
        g.st32(gp - 0x7360, second);
    }
    ret(ctx, arg(ctx, 0));
}
