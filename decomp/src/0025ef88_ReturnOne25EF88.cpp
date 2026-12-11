// 0x25EF88 ReturnOne25EF88(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25EF88, ReturnOne25EF88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 1);
}
