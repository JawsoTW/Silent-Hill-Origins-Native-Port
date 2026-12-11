// 0x29A850 OstreamRdbuf(stream) (C++ library): the stream's streambuf, read through the pointer to its virtual base
// ios (+0) and then ios::_strbuf (+0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A850, OstreamRdbuf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = g.ld32(arg(ctx, 0));
    setReg(ctx, 3, ios);
    return ret(ctx, g.ld32(ios));
}
