// 0x11D818 DoNothing_11D818(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11D818, DoNothing_11D818, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
