// 0x152218 DoNothing_152218(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x152218, DoNothing_152218, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
