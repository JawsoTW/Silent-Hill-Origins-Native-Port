// 0x29C168 StreambufPbump(sb, n) (C++ library): pbump(n), moves pptr (+0x14) on by n; returns the new pptr.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C168, StreambufPbump, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t pptr = g.ld32(sb + 0x14u) + arg(ctx, 1);
    g.st32(sb + 0x14u, pptr);
    return ret(ctx, pptr);
}
