// 0x13F618 DoNothing_13F618(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13F618, DoNothing_13F618, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
