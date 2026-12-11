// 0x101808 DoNothing_101808(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101808, DoNothing_101808, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
