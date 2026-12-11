// 0x101818 DoNothing_101818(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101818, DoNothing_101818, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
