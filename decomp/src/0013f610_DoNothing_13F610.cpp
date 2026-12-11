// 0x13F610 DoNothing_13F610(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13F610, DoNothing_13F610, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
