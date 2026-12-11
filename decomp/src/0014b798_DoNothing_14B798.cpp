// 0x14B798 DoNothing_14B798(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14B798, DoNothing_14B798, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
