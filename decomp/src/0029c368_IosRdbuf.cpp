// 0x29C368 IosRdbuf(ios) (C++ library): rdbuf(), the stream's streambuf (_strbuf, +0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C368, IosRdbuf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0)));
}
