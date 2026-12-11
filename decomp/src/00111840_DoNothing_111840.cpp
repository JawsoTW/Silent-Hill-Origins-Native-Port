// 0x111840 DoNothing_111840(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x111840, DoNothing_111840, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
