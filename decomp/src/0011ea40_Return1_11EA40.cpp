// 0x11EA40 Return1_11EA40(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11EA40, Return1_11EA40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
