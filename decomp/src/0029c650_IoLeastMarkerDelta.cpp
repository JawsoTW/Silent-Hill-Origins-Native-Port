// 0x29C650 IoLeastMarkerDelta(sb) (libio _IO_least_marker): the smallest position among the read pointer - start
// (+8 - +0xC) and every marker's position (+8) in the chain at +0x30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C650, IoLeastMarkerDelta, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t gptr = g.ld32(sb + 8u), base = g.ld32(sb + 0xCu);
    uint32_t marker = g.ld32(sb + 0x30u);
    int32_t least = static_cast<int32_t>(gptr - base);
    setReg(ctx, 3, gptr);
    while (marker != 0)
    {
        const int32_t pos = static_cast<int32_t>(g.ld32(marker + 8u));
        marker = g.ld32(marker);
        setReg(ctx, 3, static_cast<uint32_t>(pos));
        if (pos < least)
            least = pos;
    }
    setReg(ctx, 4, 0);
    setReg(ctx, 5, static_cast<uint32_t>(least));
    return ret(ctx, static_cast<uint32_t>(least));
}
