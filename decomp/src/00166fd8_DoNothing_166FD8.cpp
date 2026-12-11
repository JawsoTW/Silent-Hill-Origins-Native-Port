// 0x166FD8 DoNothing_166FD8(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x166FD8, DoNothing_166FD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
