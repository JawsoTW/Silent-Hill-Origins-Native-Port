// 0x245708 DoNothing_245708(): does nothing (an empty stub; v0 is left as it was).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x245708, DoNothing_245708, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
