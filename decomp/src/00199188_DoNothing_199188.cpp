// 0x199188 DoNothing_199188(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199188, DoNothing_199188, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
