// 0x125448 Return0_125448(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125448, Return0_125448, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
