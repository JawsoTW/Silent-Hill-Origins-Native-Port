// 0x3239B0 PutCharLimited (&p, &left, c): the snprintf output callback: 1 when no room is left; for c < 0x100 stores c (a 0 instead
// when it is the last byte of room), moves p on, left -= 1 and returns 1; else stores a 0 at p and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x3239B0, PutCharLimited, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pp = arg(ctx, 0), pLeft = arg(ctx, 1);
    const uint32_t left = g.ld32(pLeft);
    if (left == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t p = g.ld32(pp);
    if (static_cast<int64_t>(reg64(ctx, 6)) >= 0x100)
    {
        g.st8(p, 0);
        ret(ctx, 0);
        return;
    }
    g.st8(p, left == 1 ? 0 : static_cast<uint8_t>(arg(ctx, 2)));
    const uint32_t again = g.ld32(pLeft);
    g.st32(pp, p + 1);
    g.st32(pLeft, again - 1);
    ret(ctx, 1);
}
