// 0x12B678 Return2_12B678(): returns 2 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B678, Return2_12B678, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 2);
}
