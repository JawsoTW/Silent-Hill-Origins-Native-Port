// 0x1253E8 BeenGrabbedName(): the string "BeenGrabbed" (0x68BBB0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1253E8, BeenGrabbedName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x68BBB0u);
}
