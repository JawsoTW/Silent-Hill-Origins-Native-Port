// 0x171C10 DoNothing_171C10(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171C10, DoNothing_171C10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
