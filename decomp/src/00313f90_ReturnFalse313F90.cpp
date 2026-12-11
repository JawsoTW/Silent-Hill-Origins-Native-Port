// 0x313F90 ReturnFalse313F90 (): an empty handler: returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x313F90, ReturnFalse313F90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
