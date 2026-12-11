// 0x14F238 DoNothing_14F238(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14F238, DoNothing_14F238, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
