// 0x152210 DoNothing_152210(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x152210, DoNothing_152210, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
