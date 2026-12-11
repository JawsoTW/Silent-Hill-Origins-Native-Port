// 0x13B698 DoNothing_13B698(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B698, DoNothing_13B698, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
