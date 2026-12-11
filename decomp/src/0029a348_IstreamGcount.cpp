// 0x29A348 IstreamGcount(stream) (C++ library): istream::gcount(), the count of characters the last read took (+4).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A348, IstreamGcount, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 4u));
}
