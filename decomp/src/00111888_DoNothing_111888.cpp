// 0x111888 DoNothing_111888(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x111888, DoNothing_111888, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
