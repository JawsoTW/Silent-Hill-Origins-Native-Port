// 0x105560 DoNothing_105560(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x105560, DoNothing_105560, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
