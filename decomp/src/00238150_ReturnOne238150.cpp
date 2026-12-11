// 0x238150 ReturnOne238150(): returns 1 (a device callback that always succeeds).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238150, ReturnOne238150, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 1);
}
