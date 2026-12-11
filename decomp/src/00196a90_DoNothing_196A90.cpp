// 0x196A90 DoNothing_196A90(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196A90, DoNothing_196A90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
