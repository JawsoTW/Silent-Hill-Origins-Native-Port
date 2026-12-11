// 0x1FEFE0 SetWord(p, value): *p = value (only written when it differs); returns p. (Name is a guess.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FEFE0, SetWord, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0), value = arg(ctx, 1);
    if (g.ld32(p) != value)
        g.st32(p, value);
    ret(ctx, p);
}
