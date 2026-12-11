// 0x29B8F8 StreambufSetColumn(sb, column) (C++ library, libio): _cur_column (+0x48, halfword) = column + 1;
// returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B8F8, StreambufSetColumn, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t column = arg(ctx, 1) + 1u;
    setReg(ctx, 5, column);
    g.st16(arg(ctx, 0) + 0x48u, static_cast<uint16_t>(column));
    return ret(ctx, 0);
}
