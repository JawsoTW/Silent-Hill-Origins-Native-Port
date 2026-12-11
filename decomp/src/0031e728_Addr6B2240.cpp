// 0x31E728 Addr6B2240 (): returns 0x6B2240
#include "decomp_d.h"

PS2X_DECOMP(0x31E728, Addr6B2240, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0x6B2240u);
}
