// 0x2E9EB0 ClearTriple (obj, t): t = {0, 0, 0} (+8, +0, +4 order); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E9EB0, ClearTriple, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 1);
    g.st32(t + 8, 0);
    g.st32(t + 0, 0);
    g.st32(t + 4, 0);
    ret(ctx, arg(ctx, 0));
}
