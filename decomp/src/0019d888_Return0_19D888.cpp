// 0x19D888 Return0_19D888(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D888, Return0_19D888, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
