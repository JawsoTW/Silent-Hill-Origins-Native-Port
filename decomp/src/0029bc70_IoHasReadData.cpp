// 0x29BC70 IoHasReadData(fp) (C++ library, libio): 1 if the current get area is not empty: the save area's base
// (+0x24) against its end (+0x2C) while reading from the backup area (flags +0 & 0x100), else eback (+0xC) against
// read end (+8); 0 if they are equal.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BC70, IoHasReadData, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    const uint32_t flags = g.ld32(fp);
    setReg(ctx, 3, flags);
    const bool backup = (flags & 0x100u) != 0;
    const uint32_t start = g.ld32(fp + (backup ? 0x24u : 0xCu)), end = g.ld32(fp + (backup ? 0x2Cu : 8u));
    setReg(ctx, 5, start);
    return ret(ctx, start != end ? 1u : 0u);
}
