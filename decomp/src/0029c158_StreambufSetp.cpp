// 0x29C158 StreambufSetp(sb, begin, end) (C++ library): setp(), the put area: pbase = pptr = begin, epptr = end.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C158, StreambufSetp, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0), begin = arg(ctx, 1), end = arg(ctx, 2);
    g.st32(sb + 0x18u, end);
    g.st32(sb + 0x10u, begin);
    g.st32(sb + 0x14u, begin);
    return retVoid(ctx);
}
