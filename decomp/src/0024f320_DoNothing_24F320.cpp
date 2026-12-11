// 0x24F320 DoNothing_24F320(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24F320, DoNothing_24F320, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
