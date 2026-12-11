// 0x262528 DoNothing_262528(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x262528, DoNothing_262528, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
