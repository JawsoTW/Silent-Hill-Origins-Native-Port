// 0x107A60 DoNothing_107A60(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107A60, DoNothing_107A60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
