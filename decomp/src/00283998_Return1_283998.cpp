// 0x283998 Return1_283998(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x283998, Return1_283998, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
