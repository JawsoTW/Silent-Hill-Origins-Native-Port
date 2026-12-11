// 0x16E818 DoNothing_16E818(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16E818, DoNothing_16E818, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
