// 0x136D80 Return3_136D80(): returns 3 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x136D80, Return3_136D80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 3);
}
