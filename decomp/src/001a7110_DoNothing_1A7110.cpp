// 0x1A7110 DoNothing_1A7110(): an empty method.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A7110, DoNothing_1A7110, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
