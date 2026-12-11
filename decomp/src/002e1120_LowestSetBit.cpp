// 0x2E1120 LowestSetBit(bits): the number (0-31) of the lowest bit that is set, 32 when none is.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E1120, LowestSetBit, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t bits = arg(ctx, 0);
    uint32_t i = 0;
    while (i < 32 && !(bits & (1u << i)))
        ++i;
    ret(ctx, i);
}
