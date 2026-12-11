// 0x29C208 StreambufBlen(sb) (C++ library, streambuf): blen(), ebuf - base: the word at +0x20 minus the word at +0x1C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C208, StreambufBlen, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t start = g.ld32(sb + 0x1Cu);
    setReg(ctx, 3, start);
    return ret(ctx, g.ld32(sb + 0x20u) - start);
}
