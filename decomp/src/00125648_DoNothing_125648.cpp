// 0x125648 DoNothing_125648(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125648, DoNothing_125648, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
