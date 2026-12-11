// 0x29CB80 IoSetb(fp, base, end, owned) (C++ library, libio _IO_setb): frees the old buffer (+0x1C) with 0x315218
// free unless it is the user's (flags +0 bit 1, _IO_USER_BUF), sets buffer base (+0x1C) and end (+0x20), and sets
// _IO_USER_BUF when owned is 0, clears it otherwise. Returns the new flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29CB80, IoSetb, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t fp = arg(ctx, 0), base = arg(ctx, 1), end = arg(ctx, 2);
    const uint64_t owned = reg64(ctx, 7);
    const uint32_t oldBase = g.ld32(fp + 0x1Cu);
    if (oldBase != 0 && (g.ld32(fp) & 1u) == 0)
        call(rdram, ctx, runtime, 0x315218u, {oldBase});
    const uint32_t flags = g.ld32(fp);
    g.st32(fp + 0x1Cu, base);
    g.st32(fp + 0x20u, end);
    const uint32_t newFlags = owned != 0 ? (flags & ~1u) : (flags | 1u);
    g.st32(fp, newFlags);
    return ret(ctx, newFlags);
}
