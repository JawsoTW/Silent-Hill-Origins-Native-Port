// 0x321AC8 Return1_321AC8(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x321AC8, Return1_321AC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
