// 0x1D81A0 SetFlag339D90(bit, on): sets or clears bit `bit` of the flags at 0x339D90; then the mode at 0x339C74 =
// flag 1 ? (flag 4 ? 3 : 1) : (flag 8 ? 2 : 4), or 0 while flag 2 is set. Returns flags & 2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D81A0, SetFlag339D90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mask = 1u << (arg(ctx, 0) & 31u);
    uint32_t flags = g.ld32(0x339D90u);
    flags = reg64(ctx, 5) != 0 ? (flags | mask) : (flags & ~mask);
    g.st32(0x339D90u, flags);
    flags = g.ld32(0x339D90u);
    uint32_t mode;
    if (flags & 1u)
        mode = (flags & 4u) ? 3u : 1u;
    else
        mode = (flags & 8u) ? 2u : 4u;
    g.st32(0x339C74u, mode);
    const uint32_t paused = g.ld32(0x339D90u) & 2u;
    if (paused != 0)
        g.st32(0x339C74u, 0);
    ret(ctx, paused);
}
