// 0x185B90 DoNothing_185B90(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x185B90, DoNothing_185B90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
