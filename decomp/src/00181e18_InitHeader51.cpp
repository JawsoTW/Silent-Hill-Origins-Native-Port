// 0x181E18 InitHeader51(obj, a, b, c): obj = {0, (a << 27) | (c << 16) | b, 0x51, 0}; returns 0x51.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181E18, InitHeader51, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t w = (arg(ctx, 1) << 27) | (arg(ctx, 3) << 16) | arg(ctx, 2);
    g.st32(obj + 8, 0x51);
    g.st32(obj + 4, w);
    g.st32(obj + 0xC, 0);
    g.st32(obj, 0);
    ret(ctx, 0x51);
}
