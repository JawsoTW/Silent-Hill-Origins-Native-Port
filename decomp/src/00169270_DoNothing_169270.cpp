// 0x169270 DoNothing_169270(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x169270, DoNothing_169270, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
