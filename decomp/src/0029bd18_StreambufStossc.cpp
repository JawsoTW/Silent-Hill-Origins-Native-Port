// 0x29BD18 StreambufStossc(sb) (C++ library): stossc(), moves gptr (+4) on by one when it is below egptr (+8);
// returns gptr + 1 either way (the game's delay slot).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BD18, StreambufStossc, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t gptr = g.ld32(sb + 4u);
    setReg(ctx, 3, gptr);
    if (gptr < g.ld32(sb + 8u))
        g.st32(sb + 4u, gptr + 1u);
    return ret(ctx, gptr + 1u);
}
