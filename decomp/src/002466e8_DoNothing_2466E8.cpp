// 0x2466E8 DoNothing_2466E8(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2466E8, DoNothing_2466E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
