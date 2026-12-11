// 0x230310 HighestBitIndex(x): the index of the highest set bit of x (0 for 1, 31 for 0x80000000), -1 for 0.
// Shifts x right one bit at a time and counts, as the original loop does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x230310, HighestBitIndex, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    int32_t index = -1;
    if (reg64(ctx, 4) != 0)
    {
        uint32_t x = reg(ctx, 4);
        do
        {
            x >>= 1;
            index++;
        } while (x != 0);
        setReg(ctx, 4, 0);
    }
    return ret(ctx, static_cast<uint32_t>(index));
}
