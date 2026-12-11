// 0x244958 DoNothing_244958(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x244958, DoNothing_244958, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
