// 0x111838 DoNothing_111838(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x111838, DoNothing_111838, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
