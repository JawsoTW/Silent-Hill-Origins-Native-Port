// 0x248AA8 DoNothing_248AA8(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x248AA8, DoNothing_248AA8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
