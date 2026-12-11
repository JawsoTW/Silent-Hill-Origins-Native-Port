// 0x168450 DoNothing_168450(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x168450, DoNothing_168450, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
