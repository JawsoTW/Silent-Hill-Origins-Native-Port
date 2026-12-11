// 0x1794C8 DoNothing_1794C8(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1794C8, DoNothing_1794C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
