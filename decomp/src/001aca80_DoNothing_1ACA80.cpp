// 0x1ACA80 DoNothing_1ACA80(): an empty method.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ACA80, DoNothing_1ACA80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
