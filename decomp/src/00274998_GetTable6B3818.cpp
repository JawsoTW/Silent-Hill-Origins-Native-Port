// 0x274998 GetTable6B3818(): the address of the table at 0x6B3818 (.sdata).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x274998, GetTable6B3818, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0x6B3818u);
}
