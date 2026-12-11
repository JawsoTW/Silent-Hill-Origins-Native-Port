// 0x19D260 DoNothing_19D260(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D260, DoNothing_19D260, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
