// 0x13C2F0 DoNothing_13C2F0(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C2F0, DoNothing_13C2F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
