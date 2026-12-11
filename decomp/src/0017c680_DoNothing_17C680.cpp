// 0x17C680 DoNothing_17C680(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17C680, DoNothing_17C680, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
