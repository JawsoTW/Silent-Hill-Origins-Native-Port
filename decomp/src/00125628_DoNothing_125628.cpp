// 0x125628 DoNothing_125628(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125628, DoNothing_125628, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
