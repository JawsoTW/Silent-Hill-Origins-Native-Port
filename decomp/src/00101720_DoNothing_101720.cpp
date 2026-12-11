// 0x101720 DoNothing_101720(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101720, DoNothing_101720, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
