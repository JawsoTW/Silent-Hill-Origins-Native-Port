// 0x245700 DoNothing_245700(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x245700, DoNothing_245700, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
