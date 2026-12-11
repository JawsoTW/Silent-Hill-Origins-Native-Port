// 0x16C798 DoNothing_16C798(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16C798, DoNothing_16C798, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
