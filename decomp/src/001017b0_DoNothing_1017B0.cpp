// 0x1017B0 DoNothing_1017B0(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1017B0, DoNothing_1017B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
